/**
 * @file UParticleEmitter.h
 * @brief 파티클 시스템 안의 에미터 하나와 LOD 레벨 목록입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "CoreUObject/UObject.h"

#include <memory>

#include "UParticleEmitter.generated.h"

namespace Engine {

    class UParticleLODLevel;
    class UParticleModule;
    class UParticleSystemComponent;
    class FParticleEmitterInstance;

    /**
     * @brief LOD 레벨을 소유하고 파티클 한 칸의 메모리 배치(모듈 Payload 오프셋)를 계산합니다.
     * @details 모듈 구성이 바뀌면 Build()를 다시 불러야 합니다. 캐시된 에셋은 로드할 때 한 번만 Build합니다.
     */
    UCLASS()
    class UParticleEmitter final : public CoreUObject::UObject {
        GENERATED_BODY()

    public:
        /** @brief 파티클 이미터를 기본 초기 상태로 구성합니다. */
        UParticleEmitter();

        /** @brief 파티클 이미터의 수명을 종료합니다. */
        ~UParticleEmitter() override;

    public:
        /**
         * @brief Required·Spawn과 기본 모듈(Lifetime, Size, Velocity, Color)을 가진 LOD 0 하나로 에미터를 만듭니다.
         * @return 호출자가 소유권을 받는 기본 객체입니다.
         */
        static std::unique_ptr<Engine::UParticleEmitter> CreateDefault();

        /**
         * @brief 분포를 굽고 모듈 목록과 Payload 배치를 다시 계산합니다.
         */
        void Build();

        /**
         * @brief 이 에미터를 실행할 인스턴스를 만들고 초기화합니다. TypeData가 있으면 그 종류로 만듭니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         * @return 호출자가 소유권을 받는 인스턴스 객체입니다.
         */
        std::unique_ptr<Engine::FParticleEmitterInstance> CreateInstance(Engine::UParticleSystemComponent& Component) const;

        /**
         * @brief LOD 레벨 목록을 반환합니다.
         * @return LOD 레벨 목록에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<std::unique_ptr<Engine::UParticleLODLevel>>& GetLODLevels() const;

        /**
         * @return 범위 밖이면 nullptr입니다.
         * @param Index 처리에 사용할 인덱스입니다.
         */
        Engine::UParticleLODLevel* GetLODLevel(Index_t Index) const;

        /**
         * @brief 개수 LOD 레벨 목록을 반환합니다.
         * @return 개수 LOD 레벨 목록입니다.
         */
        Index_t GetNumLODLevels() const;

        /**
         * @brief LOD 레벨을 추가합니다.
         * @param Level 소유권을 전달할 레벨 객체입니다.
         */
        void AddLODLevel(std::unique_ptr<Engine::UParticleLODLevel> Level);

        /**
         * @brief SourceIndex 레벨을 모듈까지 복사해 InsertIndex에 넣습니다. Build()는 호출자가 부릅니다.
         * @param SourceIndex 처리에 사용할 소스 인덱스입니다.
         * @param InsertIndex 처리에 사용할 Insert 인덱스입니다.
         * @return 복제 LOD 레벨의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::UParticleLODLevel* DuplicateLODLevel(Index_t SourceIndex, Index_t InsertIndex);

        /**
         * @brief 레벨을 지웁니다. 마지막 하나는 지우지 않습니다. Build()는 호출자가 부릅니다.
         * @param Index 처리에 사용할 인덱스입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RemoveLODLevel(Index_t Index);

        /**
         * @brief 파티클 한 칸의 크기(바이트)입니다. 16바이트 정렬 전 값입니다.
         * @return 파티클 크기입니다.
         */
        Int32 GetParticleSize() const;

        /**
         * @brief 모듈 Payload의 시작 오프셋입니다.
         * @return Payload가 없거나 이 에미터의 모듈이 아니면 0입니다.
         * @param Module 처리에 사용할 모듈입니다.
         */
        Int32 GetModuleOffset(const Engine::UParticleModule* Module) const;

        void Serialize(Core::FArchive& Archive) override;

    private:
        /**
         * @brief 파티클 칸 크기와 모듈별 Payload 오프셋을 계산합니다.
         */
        void CacheEmitterModuleInfo();

        /**
         * @brief LOD 1 이상이 LOD 0과 같은 구조인지 검사하고 어긋나면 경고합니다.
         */
        void ValidateLODLevels() const;

        /**
         * @brief 각 레벨의 번호를 배열 순서에 맞춥니다.
         */
        void RenumberLODLevels();

    private:
        /** @brief 파티클 이미터에서 사용하는 LOD 레벨 목록입니다. */
        Core::TArray<std::unique_ptr<Engine::UParticleLODLevel>> mLODLevels{};

        /** @brief 파티클 크기입니다. */
        Int32 mParticleSize{};

        /** @brief 모듈 오프셋 목록 항목을 키로 조회하는 매핑입니다. */
        Core::TMap<const Engine::UParticleModule*, Int32> mModuleOffsets{};
    };

}
