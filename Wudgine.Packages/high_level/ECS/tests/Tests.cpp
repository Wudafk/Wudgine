#include "Test_AdvancedSharedComponents.cpp"
#include "Test_BasicECSOperations.cpp"
#include "Test_DynamicBuffer.cpp"
#include "Test_EntityCommandBuffer.cpp"
#include "Test_EntityQuery.cpp"
#include "Test_EntityQuerySimple.cpp"
#include "Test_ExcludeComponents.cpp"
#include "Test_LinkedEntityGroup.cpp"
#include "Test_PhysicsVelocitySystem.cpp"
#include "Test_ReactiveSystems.cpp"
#include "Test_SharedComponent.cpp"
#include "Test_SharedComponentInEntity.cpp"
#include "Test_SystemDependencies.cpp"
#include "Test_SystemDependenciesComplex.cpp"
#include "Test_SystemMethodResolver.cpp"

int main() {
    Test_AdvancedSharedComponents::run();
    Test_BasicECSOperations::run();
    Test_DynamicBuffer::run();
    Test_EntityCommandBuffer::run();
    Test_EntityQuery::run();
    Test_EntityQuerySimple::run();
    Test_ExcludeComponents::run();
    Test_LinkedEntityGroup::run();
    Test_PhysicsVelocitySystem::run();
    Test_ReactiveSystems::run();
    Test_SharedComponent::run();
    Test_SharedComponentInEntity::run();
    Test_SystemDependencies::run();
    Test_SystemDependenciesComplex::run();
    Test_SystemMethodResolver::run();
    return 0;
}