#pragma once

#include "groups/SimulationSystemGroup/EndSimulationGroup.hpp"
#include "groups/SimulationSystemGroup/BeginSimulationGroup.hpp"

namespace ECS {
    class PrimaryGroups {
    public:
        template<typename TRegistrator>
        static void RegisterGroups(TRegistrator &p_registrator) {
            p_registrator.template RegisterSystem<InitializationSystemGroup>();

            //===

            p_registrator.template RegisterSystem<SimulationSystemGroup>();
            //-
            p_registrator.template RegisterSystem<BeginSimulationGroup>();

            p_registrator.template RegisterSystem<VariableRateSimulationSystemGroup>();
            p_registrator.template RegisterSystem<FixedStepSimulationSystemGroup>();
            p_registrator.template RegisterSystem<LateSimulationSystemGroup>();


            p_registrator.template RegisterSystem<EndSimulationGroup>();
            //===

            p_registrator.template RegisterSystem<PresentationSystemGroup>();
        }
    };
}