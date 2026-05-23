import json
import pathlib
import os

import pytest

from testsuite.databases.pgsql import discover


pytest_plugins = [
    'pytest_userver.plugins.postgresql',
]


@pytest.fixture(scope='session')
def service_binary(pytestconfig):
    binary = pytestconfig.option.service_binary
    if binary:
        return pathlib.Path(binary)
    return pathlib.Path(
        os.environ.get('REDIRECT_SERVICE_BINARY', 'redirect-service'),
    )


@pytest.fixture(scope='session')
def service_source_dir():
    return pathlib.Path(__file__).parent.parent


@pytest.fixture(scope='session')
def service_config_path(service_source_dir):
    return service_source_dir / 'configs' / 'config.yaml'


@pytest.fixture(scope='session')
def service_config_vars_path(service_source_dir):
    return service_source_dir / 'configs' / 'config_vars.yaml'


@pytest.fixture(scope='session')
def userver_config_vars(pgsql_local):
    return {
        'DB_CONNECTION': pgsql_local.get_connection_info(
            conninfo='postgresql://cppshort:cppshort@localhost:5432/cppshort',
        ),
    }


@pytest.fixture(scope='session')
def pgsql_local(service_source_dir, pgsql_local_create):
    schemas = discover.find_schemas(
        'cppshort',
        [service_source_dir.joinpath('migrations')],
    )
    return pgsql_local_create(list(schemas.values()))


@pytest.fixture(scope='session')
def service_env():
    """Provide secdist config with Redis settings for testsuite."""
    secdist_config = {
        'redis_settings': {
            'cppshort-redis': {
                'password': '',
                'sentinels': [
                    {'host': 'localhost', 'port': 6379}
                ],
                'shards': [
                    {'name': 'master0'}
                ]
            }
        }
    }
    return {'SECDIST_CONFIG': json.dumps(secdist_config)}


@pytest.fixture(scope='session')
def service_port(_original_service_config):
    """Override to use fixed port 8083 for redirect-service."""
    return 8083
