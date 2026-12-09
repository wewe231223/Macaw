/**
 * @file UParticleModuleTypeDataMesh.h
 * @brief 파티클마다 스태틱 메시를 그리는 메시 에미터 TypeData입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "Engine/Particles/Module/UParticleModuleTypeDataBase.h"
#include "UParticleModuleTypeDataMesh.generated.h"

namespace Engine {

    /**
     * @brief 메시 에미터 설정입니다. 메시는 경로로 두고 실행하는 컴포넌트가 로드합니다.
     * @details 메시 파티클은 그림자를 드리우지 않습니다.
     */
    UCLASS()
    class UParticleModuleTypeDataMesh final : public Engine::UParticleModuleTypeDataBase {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 타입 데이터 메시를 기본 초기 상태로 구성합니다. */
        UParticleModuleTypeDataMesh();

        /** @brief 파티클 모듈 타입 데이터 메시의 수명을 종료합니다. */
        ~UParticleModuleTypeDataMesh() override;

    public:
        std::unique_ptr<Engine::FParticleEmitterInstance> CreateInstance(const Engine::UParticleEmitter& Emitter, Engine::UParticleSystemComponent& Component) const override;

        void BakeDistributions() override;

        /**
         * @brief 메시 경로를 반환합니다.
         * @return 메시 경로에 대한 읽기 전용 참조입니다.
         */
        const Core::FString& GetMeshPath() const;

        /**
         * @brief 메시 경로를 설정합니다.
         * @param Path 작업 대상 경로입니다.
         */
        void SetMeshPath(const Core::FString& Path);

        /**
         * @brief true면 메시 슬롯 머티리얼 대신 Required 모듈의 머티리얼로 모든 슬롯을 그립니다.
         * @return 재정의 머티리얼 조건을 만족하면 true입니다.
         */
        bool IsOverrideMaterial() const;

        /**
         * @brief 재정의 머티리얼을 설정합니다.
         * @param OverrideMaterial 재정의 머티리얼 여부를 지정합니다.
         */
        void SetOverrideMaterial(bool OverrideMaterial);

        /**
         * @brief 생성할 때의 초기 회전(도)입니다. X = Roll, Y = Pitch, Z = Yaw입니다.
         * @return 롤 피치 요에 대한 읽기 전용 참조입니다.
         */
        const Engine::FVectorDistribution& GetRollPitchYaw() const;

        /**
         * @brief 롤 피치 요를 반환합니다.
         * @return 롤 피치 요에 대한 참조입니다.
         */
        Engine::FVectorDistribution& GetRollPitchYaw();

    private:
        /** @brief 파티클 모듈 타입 데이터 메시에 사용하는 메시 경로 문자열입니다. */
        UPROPERTY(Edit, Serialize, Category = "Mesh", Name = "Mesh", Meta = (AssetType = "Mesh", EmptyLabel = "None"), Getter = GetMeshPath, Setter = SetMeshPath)
        Core::FString mMeshPath{};

        /** @brief 재정의 머티리얼 여부를 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Mesh", Getter = IsOverrideMaterial, Setter = SetOverrideMaterial)
        bool mOverrideMaterial{};

        /** @brief 롤 피치 요입니다. */
        UPROPERTY(Edit, Serialize, Category = "Orientation")
        Engine::FVectorDistribution mRollPitchYaw{};
    };

}
