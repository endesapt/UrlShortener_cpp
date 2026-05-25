#include <userver/components/minimal_server_component_list.hpp>
#include <userver/clients/dns/component.hpp>
#include <userver/server/handlers/ping.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/storages/redis/component.hpp>
#include <userver/storages/secdist/component.hpp>
#include <userver/storages/secdist/provider_component.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/utils/daemon_run.hpp>

#include "components/slug_event_publisher.hpp"
#include "handlers/create_link.hpp"
#include "handlers/delete_link.hpp"
#include "handlers/get_link.hpp"
#include "middleware/jwt_auth.hpp"
#include "middleware/jwt_auth_middleware.hpp"
#include "middleware/jwt_auth_pipeline_builder.hpp"
#include "repo/link_repo.hpp"

int main(int argc, char* argv[]) {
    const auto component_list =
        userver::components::MinimalServerComponentList()
            .Append<userver::server::handlers::Ping>()
            .Append<userver::components::TestsuiteSupport>()
            .Append<userver::components::Postgres>("postgres-database")
            .Append<userver::components::Redis>()
            .Append<userver::components::Secdist>()
            .Append<userver::components::DefaultSecdistProvider>()
            .Append<userver::clients::dns::Component>()
            .Append<cppshort::LinkRepo>()
            .Append<cppshort::SlugEventPublisher>()
            .Append<cppshort::JwtValidator>()
            .Append<cppshort::JwtAuthMiddlewareFactory>()
            .Append<cppshort::JwtAuthPipelineBuilder>("jwt-auth-pipeline-builder")
            .Append<cppshort::CreateLinkHandler>()
            .Append<cppshort::GetLinkHandler>()
            .Append<cppshort::DeleteLinkHandler>();

    return userver::utils::DaemonMain(argc, argv, component_list);
}
