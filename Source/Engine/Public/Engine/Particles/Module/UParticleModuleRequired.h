/**
 * @file UParticleModuleRequired.h
 * @brief 에미터 전체의 루프·공간·머티리얼 규칙을 담는 필수 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Literals/QuantityTypes.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "Engine/Particles/UParticleModule.h"
#include "UParticleModuleRequired.generated.h"

namespace Engine {

    /**
     * @brief SubUV 칸을 고르는 방식입니다.
     */
    UENUM()
    enum class EParticleSubUVInterpMethod : Uint8 {
        None, ///< 아틀라스 프레임 사이의 SubUV 전환을 사용하지 않습니다.
        Linear, ///< 순차로 지정된 아틀라스 프레임을 표시합니다.
        LinearBlend, ///< 순차 프레임과 다음 프레임 사이를 블렌딩합니다.
        Random, ///< 무작위로 고른 아틀라스 프레임을 표시합니다.
        RandomBlend ///< 무작위 아틀라스 프레임 사이의 블렌딩을 사용합니다.
    };

    /**
     * @brief 반투명 파티클을 그리는 순서입니다.
     */
    UENUM()
    enum class EParticleSortMode : Uint8 {
        None, ///< 반투명 파티클의 순서를 별도로 정렬하지 않습니다.
        ViewProjDepth, ///< 뷰 투영 깊이를 기준으로 정렬합니다.
        DistanceToView, ///< 카메라와의 거리를 기준으로 정렬합니다.
        AgeOldestFirst, ///< 오래된 파티클부터 정렬합니다.
        AgeNewestFirst ///< 가장 최근 파티클부터 정렬합니다.
    };

    /**
     * @brief 에미터 전체 규칙입니다. 파티클을 직접 바꾸지 않으며 LOD 레벨의 Required 슬롯에만 둡니다.
     */
    UCLASS()
    class UParticleModuleRequired final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 필수를 기본 초기 상태로 구성합니다. */
        UParticleModuleRequired();

        /** @brief 파티클 모듈 필수의 수명을 종료합니다. */
        ~UParticleModuleRequired() override;

    public:
        /**
         * @brief 이미터가 모듈을 분류할 때 사용하는 유형을 반환합니다.
         * @return 모듈 타입입니다.
         */
        Engine::EParticleModuleType GetModuleType() const override;

        /**
         * @brief 한 루프의 길이이며 0이면 루프 없이 계속 생성합니다.
         * @return 이미터 지속 시간입니다.
         */
        Core::FTime GetEmitterDuration() const;

        /**
         * @brief 이미터 지속 시간을 설정합니다.
         * @param Duration 처리에 사용할 지속 시간입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetEmitterDuration(Core::FTime Duration);

        /**
         * @brief 반복 횟수이며 0이면 무한입니다.
         * @return 이미터 Loops입니다.
         */
        Uint32 GetEmitterLoops() const;

        /**
         * @brief 이미터 Loops를 설정합니다.
         * @param Loops 처리에 사용할 Loops입니다.
         */
        void SetEmitterLoops(Uint32 Loops);

        /**
         * @brief 루프 시작 전 생성하지 않고 기다리는 시간입니다.
         * @return 이미터 지연입니다.
         */
        Core::FTime GetEmitterDelay() const;

        /**
         * @brief 이미터 지연을 설정합니다.
         * @param Delay 처리에 사용할 지연입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetEmitterDelay(Core::FTime Delay);

        /**
         * @brief 지연 첫 번째 Loop 전용 상태인지 확인합니다.
         * @return 지연 첫 번째 Loop 전용 조건을 만족하면 true입니다.
         */
        bool IsDelayFirstLoopOnly() const;

        /**
         * @brief 지연 첫 번째 Loop 전용을 설정합니다.
         * @param FirstLoopOnly 첫 번째 Loop 전용 여부를 지정합니다.
         */
        void SetDelayFirstLoopOnly(bool FirstLoopOnly);

        /**
         * @brief 이번 루프에 적용할 지연입니다.
         * @param LoopIndex 0부터 세는 루프 번호입니다.
         * @return 지연 용 Loop입니다.
         */
        Core::FTime GetDelayForLoop(Uint32 LoopIndex) const;

        /**
         * @brief true면 파티클이 컴포넌트 공간에서 시뮬레이션되어 컴포넌트를 따라 움직입니다.
         * @return 사용 로컬 공간 조건을 만족하면 true입니다.
         */
        bool IsUseLocalSpace() const;

        /**
         * @brief 사용 로컬 공간을 설정합니다.
         * @param UseLocalSpace 로컬 공간을 사용할지 지정합니다.
         */
        void SetUseLocalSpace(bool UseLocalSpace);

        /**
         * @brief 동시에 살아 있을 수 있는 최대 수이며 0이면 메모리 한도(65535)까지입니다.
         * @return 최대 활성 파티클 목록입니다.
         */
        Uint32 GetMaxActiveParticles() const;

        /**
         * @brief 최대 활성 파티클 목록을 설정합니다.
         * @param MaxActiveParticles 처리에 사용할 최대 활성 파티클 목록입니다.
         */
        void SetMaxActiveParticles(Uint32 MaxActiveParticles);

        /**
         * @brief 머티리얼 경로를 반환합니다.
         * @return 머티리얼 경로에 대한 읽기 전용 참조입니다.
         */
        const Core::FString& GetMaterialPath() const;

        /**
         * @brief 머티리얼 경로를 설정합니다.
         * @param Path 작업 대상 경로입니다.
         */
        void SetMaterialPath(const Core::FString& Path);

        /**
         * @brief 정렬 모드를 반환합니다.
         * @return 정렬 모드입니다.
         */
        Engine::EParticleSortMode GetSortMode() const;

        /**
         * @brief 정렬 모드를 설정합니다.
         * @param SortMode 처리에 사용할 정렬 모드입니다.
         */
        void SetSortMode(Engine::EParticleSortMode SortMode);

        /**
         * @brief 서브 UV 방식을 반환합니다.
         * @return 서브 UV 방식입니다.
         */
        Engine::EParticleSubUVInterpMethod GetSubUVMethod() const;

        /**
         * @brief 하위 이미지 목록 가로를 반환합니다.
         * @return 하위 이미지 목록 가로입니다.
         */
        Uint32 GetSubImagesHorizontal() const;

        /**
         * @brief 하위 이미지 목록 세로를 반환합니다.
         * @return 하위 이미지 목록 세로입니다.
         */
        Uint32 GetSubImagesVertical() const;

        /**
         * @brief 전체 하위 이미지 목록을 반환합니다.
         * @return 전체 하위 이미지 목록입니다.
         */
        Uint32 GetTotalSubImages() const;

        /**
         * @brief Random 방식에서 칸을 다시 뽑는 간격(수명 비율)입니다. 0이면 매 프레임, 1 이상이면 생성 때 한 번입니다.
         * @return 난수 이미지 시간입니다.
         */
        float GetRandomImageTime() const;

        /**
         * @brief 서브 UV를 사용하는지 확인합니다.
         * @return 서브 UV 조건을 만족하면 true입니다.
         */
        bool UsesSubUV() const;

        /**
         * @brief SubUV 설정을 한 번에 바꿉니다. 칸 수는 최소 1입니다.
         * @param Method 처리에 사용할 방식입니다.
         * @param Horizontal 처리에 사용할 가로입니다.
         * @param Vertical 처리에 사용할 세로입니다.
         * @param RandomImageTime 처리에 사용할 난수 이미지 시간입니다.
         */
        void SetSubUV(Engine::EParticleSubUVInterpMethod Method, Uint32 Horizontal, Uint32 Vertical, float RandomImageTime);

    private:
        /** @brief 이미터 지속 시간입니다. */
        UPROPERTY(Edit, Serialize, Category = "Duration", Getter = GetEmitterDuration, Setter = SetEmitterDuration)
        Core::FTime mEmitterDuration{};

        /** @brief 이미터 Loops입니다. */
        UPROPERTY(Edit, Serialize, Category = "Duration", Getter = GetEmitterLoops, Setter = SetEmitterLoops)
        Uint32 mEmitterLoops{};

        /** @brief 이미터 지연입니다. */
        UPROPERTY(Edit, Serialize, Category = "Delay", Getter = GetEmitterDelay, Setter = SetEmitterDelay)
        Core::FTime mEmitterDelay{};

        /** @brief 지연 첫 번째 Loop 전용 여부를 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Delay", Getter = IsDelayFirstLoopOnly, Setter = SetDelayFirstLoopOnly)
        bool mDelayFirstLoopOnly{};

        /** @brief 로컬 공간 사용할지 지정합니다. */
        UPROPERTY(Edit, Serialize, Category = "Emitter", Getter = IsUseLocalSpace, Setter = SetUseLocalSpace)
        bool mUseLocalSpace{};

        /** @brief 최대 활성 파티클 목록입니다. */
        UPROPERTY(Edit, Serialize, Category = "Emitter", Getter = GetMaxActiveParticles, Setter = SetMaxActiveParticles)
        Uint32 mMaxActiveParticles{};

        /** @brief 파티클 모듈 필수에 사용하는 머티리얼 경로 문자열입니다. */
        UPROPERTY(Edit, Serialize, Category = "Emitter", Name = "Material", Meta = (AssetType = "Material", EmptyLabel = "Default particle material"), Getter = GetMaterialPath, Setter = SetMaterialPath)
        Core::FString mMaterialPath{};

        /** @brief 정렬 모드입니다. */
        UPROPERTY(Edit, Serialize, Category = "Rendering", Getter = GetSortMode, Setter = SetSortMode)
        Engine::EParticleSortMode mSortMode{Engine::EParticleSortMode::None};

        /** @brief 보간 방식입니다. */
        UPROPERTY(Edit, Serialize, Category = "SubUV")
        Engine::EParticleSubUVInterpMethod mInterpolationMethod{Engine::EParticleSubUVInterpMethod::None};

        /** @brief 하위 이미지 목록 가로입니다. */
        UPROPERTY(Edit, Serialize, Category = "SubUV")
        Uint32 mSubImagesHorizontal{1};

        /** @brief 하위 이미지 목록 세로입니다. */
        UPROPERTY(Edit, Serialize, Category = "SubUV")
        Uint32 mSubImagesVertical{1};

        /** @brief 난수 이미지 시간입니다. */
        UPROPERTY(Edit, Serialize, Category = "SubUV")
        float mRandomImageTime{};
    };

}
