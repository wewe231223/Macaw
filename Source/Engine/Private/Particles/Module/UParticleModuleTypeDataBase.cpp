/**
 * @file
 * @brief 스프라이트 이외의 이미터 렌더링 유형에서 사용하는 공통 타입 데이터입니다.
 * @ingroup Engine
 */

#include "Engine/Particles/Module/UParticleModuleTypeDataBase.h"
#include "Engine/Particles/FParticleEmitterInstance.h"

namespace Engine {

    Engine::UParticleModuleTypeDataBase::UParticleModuleTypeDataBase() = default;

    Engine::UParticleModuleTypeDataBase::~UParticleModuleTypeDataBase() = default;

    Engine::EParticleModuleType Engine::UParticleModuleTypeDataBase::GetModuleType() const {
        return Engine::EParticleModuleType::TypeData;
    }

    std::unique_ptr<Engine::FParticleEmitterInstance> Engine::UParticleModuleTypeDataBase::CreateInstance(const Engine::UParticleEmitter&, Engine::UParticleSystemComponent&) const {
        return nullptr;
    }

}
