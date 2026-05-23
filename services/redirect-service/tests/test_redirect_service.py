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
