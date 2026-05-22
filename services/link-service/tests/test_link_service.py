import pytest


async def test_create_link(service_client):
    """POST /api/links — создаёт короткую ссылку."""
    response = await service_client.post(
        '/api/links',
        json={'long_url': 'https://github.com'},
    )
    assert response.status == 201
    body = response.json()
    assert 'slug' in body
    assert body['long_url'] == 'https://github.com'
    assert 'created_at' in body


async def test_create_link_invalid_url(service_client):
    """POST /api/links с невалидным URL — 400."""
    response = await service_client.post(
        '/api/links',
        json={'long_url': 'not-a-url'},
    )
    assert response.status == 400


async def test_create_link_no_body(service_client):
    """POST /api/links без тела — 400."""
    response = await service_client.post('/api/links')
    assert response.status == 400


async def test_get_link(service_client):
    """GET /api/links/{slug} — возвращает ссылку."""
    create_resp = await service_client.post(
        '/api/links',
        json={'long_url': 'https://example.com'},
    )
    slug = create_resp.json()['slug']

    response = await service_client.get(f'/api/links/{slug}')
    assert response.status == 200
    body = response.json()
    assert body['slug'] == slug
    assert body['long_url'] == 'https://example.com'


async def test_get_link_not_found(service_client):
    """GET /api/links/{slug} с несуществующим slug — 404."""
    response = await service_client.get('/api/links/nonexistent')
    assert response.status == 404


async def test_delete_link(service_client):
    """DELETE /api/links/{slug} — удаляет ссылку (soft delete)."""
    create_resp = await service_client.post(
        '/api/links',
        json={'long_url': 'https://example.com'},
    )
    slug = create_resp.json()['slug']

    response = await service_client.delete(f'/api/links/{slug}')
    assert response.status == 204


async def test_delete_link_not_found(service_client):
    """DELETE /api/links/{slug} с несуществующим slug — 404."""
    response = await service_client.delete('/api/links/nonexistent')
    assert response.status == 404


async def test_get_deleted_link(service_client):
    """GET удалённой ссылки — 404."""
    create_resp = await service_client.post(
        '/api/links',
        json={'long_url': 'https://example.com'},
    )
    slug = create_resp.json()['slug']

    await service_client.delete(f'/api/links/{slug}')

    response = await service_client.get(f'/api/links/{slug}')
    assert response.status == 404
