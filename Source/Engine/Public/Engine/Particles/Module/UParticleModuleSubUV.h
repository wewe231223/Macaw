/**
 * @file UParticleModuleSubUV.h
 * @brief 텍스처 아틀라스의 어느 칸을 그릴지 파티클마다 정하는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleSubUV.generated.h"

namespace Engine {

    class UParticleModuleRequired;

    /**
     * @brief SubUV 모듈이 파티클마다 저장하는 값입니다.
     */
    struct FFullSubUVPayload {
    public:
        /**
         * @brief 정수부는 칸 번호, 소수부는 다음 칸과 섞는 비율입니다.
         */
        float mImageIndex{};

        /**
         * @brief Random 방식에서 마지막으로 칸을 뽑은 수명 진행도입니다. 0이면 아직 뽑지 않았습니다.
         */
        float mRandomImageTime{};
    };

    /**
     * @brief 칸 수와 방식은 Required 모듈의 SubUV 설정을 따릅니다.
     * @details Linear 방식은 수명 진행도(0~1)를 SubImageIndex 분포에 넣어 칸 번호를 얻습니다.
     */
    UCLASS()
    class UParticleModuleSubUV final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 서브 UV를 기본 초기 상태로 구성합니다. */
        UParticleModuleSubUV();

        /** @brief 파티클 모듈 서브 UV의 수명을 종료합니다. */
        ~UParticleModuleSubUV() override;

    public:
        /**
         * @brief 이미터가 모듈을 분류할 때 사용하는 유형을 반환합니다.
         * @return 모듈 타입입니다.
         */
        Engine::EParticleModuleType GetModuleType() const override;

        void Spawn(Engine::FParticleEmitterInstance& Owner, Int32 Offset, float SpawnTime, Engine::FBaseParticle& Particle) const override;

        /**
         * @brief 매 프레임 살아 있는 파티클을 갱신합니다. IsUpdateModule()이 true일 때만 불립니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Offset 처리에 사용할 오프셋입니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void Update(Engine::FParticleEmitterInstance& Owner, Int32 Offset, float DeltaTime) const override;

        /**
         * @brief 파티클마다 필요한 페이로드 크기(바이트)입니다.
         * @return 필수 바이트입니다.
         */
        Uint32 RequiredBytes() const override;

        void BakeDistributions() override;

        /**
         * @brief 하위 이미지 인덱스를 반환합니다.
         * @return 하위 이미지 인덱스에 대한 참조입니다.
         */
        Engine::FFloatDistribution& GetSubImageIndex();

    private:
        /**
         * @brief 파티클 모듈 서브 UV에서 계산하거나 보관한 Determine 이미지 인덱스를 반환합니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Required 처리에 사용할 필수입니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @param Payload 처리한 페이로드를 기록할 인수입니다.
         * @return Determine 이미지 인덱스입니다.
         */
        float DetermineImageIndex(Engine::FParticleEmitterInstance& Owner, const Engine::UParticleModuleRequired& Required, const Engine::FBaseParticle& Particle, Engine::FFullSubUVPayload& Payload) const;

    private:
        /**
         * @brief Linear 방식에서 수명 진행도를 칸 번호로 바꿉니다. 마지막 키 값을 (칸 수 - 1)로 맞춰야 전체 칸을 돕니다.
         */
        UPROPERTY(Edit, Serialize, Category = "SubUV")
        Engine::FFloatDistribution mSubImageIndex{};
    };

}
