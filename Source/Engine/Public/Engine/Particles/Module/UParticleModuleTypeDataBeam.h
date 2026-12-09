/**
 * @file UParticleModuleTypeDataBeam.h
 * @brief 에미터에서 목표까지 띠를 그리는 빔 에미터 TypeData입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Literals/QuantityTypes.h"

#include "Core/Types.h"
#include "Core/Math/FVector.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "Engine/Particles/Module/UParticleModuleTypeDataBase.h"
#include "UParticleModuleTypeDataBeam.generated.h"

namespace Engine {

    /**
     * @brief 빔 끝점을 정하는 방식입니다.
     */
    UENUM()
    enum class EBeamMethod : Uint8 {
        /**
         * @brief 에미터 X축 방향으로 Distance만큼 갑니다.
         */
        Distance,
        /**
         * @brief 에미터 기준 TargetPoint로 갑니다.
         */
        Target
    };

    /**
     * @brief 빔 에미터 설정입니다. 파티클 하나가 빔 하나입니다.
     */
    UCLASS()
    class UParticleModuleTypeDataBeam final : public Engine::UParticleModuleTypeDataBase {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 타입 데이터 빔을 기본 초기 상태로 구성합니다. */
        UParticleModuleTypeDataBeam();

        /** @brief 파티클 모듈 타입 데이터 빔의 수명을 종료합니다. */
        ~UParticleModuleTypeDataBeam() override;

    public:
        std::unique_ptr<Engine::FParticleEmitterInstance> CreateInstance(const Engine::UParticleEmitter& Emitter, Engine::UParticleSystemComponent& Component) const override;

        /**
         * @brief 이미터가 모듈을 분류할 때 사용하는 유형을 반환합니다.
         * @return 모듈 타입입니다.
         */
        Engine::EParticleModuleType GetModuleType() const override;

        /**
         * @brief 빔 방식을 반환합니다.
         * @return 빔 방식입니다.
         */
        Engine::EBeamMethod GetBeamMethod() const;

        /**
         * @brief 동시에 있을 수 있는 빔 수이며 최소 1입니다.
         * @return 최대 빔 개수입니다.
         */
        Uint32 GetMaxBeamCount() const;

        /**
         * @brief 빔을 축 둘레로 나눠 겹쳐 그릴 판 수이며 최소 1입니다.
         * @return Sheets입니다.
         */
        Uint32 GetSheets() const;

        /**
         * @brief 노이즈가 없을 때 빔을 나누는 칸 수이며 최소 1입니다.
         * @return Segments입니다.
         */
        Uint32 GetSegments() const;

        /**
         * @brief 빔 전체 길이에 텍스처가 반복되는 횟수입니다.
         * @return 텍스처 타일입니다.
         */
        float GetTextureTile() const;

        /**
         * @brief Distance 방식의 빔 길이(m)입니다.
         * @return 거리입니다.
         */
        Core::FLength GetDistance() const;

        /**
         * @brief Target 방식의 에미터 기준 끝점(m)입니다.
         * @return 대상 점에 대한 읽기 전용 참조입니다.
         */
        const FVector& GetTargetPoint() const;

    private:
        /** @brief 빔 방식입니다. */
        UPROPERTY(Edit, Serialize, Category = "Beam")
        Engine::EBeamMethod mBeamMethod{Engine::EBeamMethod::Distance};

        /** @brief 최대 빔 개수입니다. */
        UPROPERTY(Edit, Serialize, Category = "Beam")
        Uint32 mMaxBeamCount{1};

        /** @brief Sheets입니다. */
        UPROPERTY(Edit, Serialize, Category = "Rendering")
        Uint32 mSheets{1};

        /** @brief Segments입니다. */
        UPROPERTY(Edit, Serialize, Category = "Rendering")
        Uint32 mSegments{10};

        /** @brief 텍스처 타일입니다. */
        UPROPERTY(Edit, Serialize, Category = "Rendering")
        float mTextureTile{1.0f};

        /** @brief 파티클 모듈 타입 데이터 빔에 사용하는 거리입니다. */
        UPROPERTY(Edit, Serialize, Category = "Beam")
        Core::FLength mDistance{Core::FLength::FromBase(1.0f)};

        /** @brief 대상 점입니다. */
        UPROPERTY(Edit, Serialize, Category = "Beam")
        FVector mTargetPoint{1.0f, 0.0f, 0.0f};
    };

}
