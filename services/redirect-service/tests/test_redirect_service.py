import pytest


async def test_redirect_existing_link(service_client, pgsql):
    """GET /{slug} — 302 Found с Location header."""
    pgsql['001_create_links'].apply_queries([
        "INSERT INTO links (slug, long_url, is_active, created_at) "
        "VALUES ('test123', 'https://example.com/redirect-test', true, NOW())",
    ])

    # Форсим обновление bloom-filter, иначе новый slug не виден до next update
    await service_client.invalidate_caches()

    response = await service_client.get('/test123', allow_redirects=False)
    assert response.status == 302
    assert response.headers['Location'] == 'https://example.com/redirect-test'


async def test_redirect_not_found(service_client):
    """GET /{slug} с несуществующим slug — 404."""
    response = await service_client.get('/nonexistent')
    assert response.status == 404


async def test_redirect_deleted_link(service_client, pgsql):
    """GET удалённой ссылки — 404."""
    pgsql['001_create_links'].apply_queries([
        "INSERT INTO links (slug, long_url, is_active, created_at) "
        "VALUES ('deleted1', 'https://example.com/deleted', false, NOW())",
    ])

    # Форсим обновление bloom-filter
    await service_client.invalidate_caches()

    response = await service_client.get('/deleted1')
    assert response.status == 404


async def test_rate_limit_allowed(service_client, pgsql):
    """Несколько запросов подряд — не превышают burst, все 302."""
    pgsql['001_create_links'].apply_queries([
        "INSERT INTO links (slug, long_url, is_active, created_at) "
        "VALUES ('ratelimit1', 'https://example.com', true, NOW())",
    ])
    await service_client.invalidate_caches()

    # 3 запроса подряд — в пределах burst=200
    for _ in range(3):
        response = await service_client.get('/ratelimit1', allow_redirects=False)
        assert response.status == 302


async def test_rate_limit_exceeded(service_client, pgsql):
    """Исчерпать burst — последующие запросы получают 429."""
    import asyncio

    pgsql['001_create_links'].apply_queries([
        "INSERT INTO links (slug, long_url, is_active, created_at) "
        "VALUES ('ratelimit2', 'https://example.com', true, NOW())",
    ])
    await service_client.invalidate_caches()

    # Делаем 300 запросов (200 burst + запас на refill)
    # Батчами по 50 чтобы не перегрузить aiohttp
    got_429 = False
    for batch in range(6):
        tasks = [
            service_client.get('/ratelimit2', allow_redirects=False)
            for _ in range(50)
        ]
        responses = await asyncio.gather(*tasks)
        for response in responses:
            if response.status == 429:
                got_429 = True
                break
            assert response.status == 302
        if got_429:
            break

    assert got_429, "Expected 429 after burst exhaustion"
