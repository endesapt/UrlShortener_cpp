#include <userver/components/minimal_server_component_list.hpp>
#include <userver/clients/dns/component.hpp>
#include <userver/server/handlers/ping.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/utils/daemon_run.hpp>

#include "handlers/redirect.hpp"
#include "resolver/resolver.hpp"

int main(int argc, char* argv[]) {
    const auto component_list =
        userver::components::MinimalServerComponentList()
            .Append<userver::server::handlers::Ping>()
            .Append<userver::components::TestsuiteSupport>()
            .Append<userver::components::Postgres>("postgres-database")
            .Append<userver::clients::dns::Component>()
            .Append<cppshort::ResolverRepo>()
            .Append<cppshort::RedirectHandler>();

    return userver::utils::DaemonMain(argc, argv, component_list);
}
