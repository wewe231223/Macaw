/**
 * @file UParticleLODLevel.h
 * @brief 에미터 LOD 한 단계의 모듈 구성입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "CoreUObject/UObject.h"

#include <memory>

#include "UParticleLODLevel.generated.h"

namespace Engine {

    class UParticleModule;
    class UParticleModuleRequired;
    class UParticleModuleSpawn;
    class UParticleModuleTypeDataBase;
    class UParticleModuleEventGenerator;
    class UParticleModuleEventReceiverBase;

    /**
     * @brief LOD 한 단계에서 실행할 모듈을 소유합니다.
     * @details Required·Spawn·TypeData는 전용 슬롯에 두고 일반 모듈 목록(mModules)에는 넣지 않습니다.
     *          모든 LOD 레벨은 LOD 0과 같은 순서·종류의 모듈을 가져야 Payload 칸이 맞습니다.
     */
    UCLASS()
    class UParticleLODLevel final : public CoreUObject::UObject {
        GENERATED_BODY()

    public:
        /** @brief 파티클 LOD 레벨을 기본 초기 상태로 구성합니다. */
        UParticleLODLevel();

        /** @brief 파티클 LOD 레벨의 수명을 종료합니다. */
        ~UParticleLODLevel() override;

    public:
        /**
         * @brief Required·Spawn 모듈을 기본값으로 채운 레벨을 만듭니다.
         * @return 호출자가 소유권을 받는 기본 객체입니다.
         */
        static std::unique_ptr<Engine::UParticleLODLevel> CreateDefault();

        /**
         * @brief 일반 모듈 목록에서 생성·갱신 단계 목록을 다시 만듭니다.
         */
        void UpdateModuleLists();

        /**
         * @brief 모든 모듈의 분포를 다시 굽습니다.
         */
        void BakeDistributions();

        /**
         * @brief 직렬화로 모듈까지 깊게 복사합니다.
         * @return 실패하면 nullptr입니다.
         */
        std::unique_ptr<Engine::UParticleLODLevel> Duplicate() const;

        /**
         * @brief 레벨을 반환합니다.
         * @return 레벨입니다.
         */
        Int32 GetLevel() const;

        /**
         * @brief 레벨을 설정합니다.
         * @param Level 처리에 사용할 레벨입니다.
         */
        void SetLevel(Int32 Level);

        /**
         * @brief 활성화되어 있는지 확인합니다.
         * @return 활성화되어 있으면 true입니다.
         */
        bool IsEnabled() const;

        /**
         * @brief 활성화를 설정합니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void SetEnabled(bool Enabled);

        /**
         * @brief 필수 모듈을 반환합니다.
         * @return 필수 모듈의 주소입니다.
         */
        Engine::UParticleModuleRequired* GetRequiredModule() const;

        /**
         * @brief 생성 모듈을 반환합니다.
         * @return 생성 모듈의 주소입니다.
         */
        Engine::UParticleModuleSpawn* GetSpawnModule() const;

        /**
         * @brief TypeData 모듈이며 없으면 기본 스프라이트 에미터입니다.
         * @return 타입 데이터 모듈의 주소입니다.
         */
        Engine::UParticleModuleTypeDataBase* GetTypeDataModule() const;

        /**
         * @brief 타입 데이터 모듈을 설정합니다.
         * @param Module 소유권을 전달할 모듈 객체입니다.
         */
        void SetTypeDataModule(std::unique_ptr<Engine::UParticleModuleTypeDataBase> Module);

        /**
         * @brief 모듈 목록을 반환합니다.
         * @return 모듈 목록에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<std::unique_ptr<Engine::UParticleModule>>& GetModules() const;

        /**
         * @brief 모듈 인덱스를 찾습니다.
         * @return 없으면 -1입니다.
         * @param Module 처리에 사용할 모듈입니다.
         */
        Int32 FindModuleIndex(const Engine::UParticleModule* Module) const;

        /**
         * @brief 일반 모듈을 목록 끝에 붙입니다. 전용 슬롯 종류는 거부합니다.
         * @param Module 소유권을 전달할 모듈 객체입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool AddModule(std::unique_ptr<Engine::UParticleModule> Module);

        /**
         * @brief 일반 모듈을 지정 위치에 넣습니다. 범위를 넘으면 끝에 넣습니다.
         * @param Module 소유권을 전달할 모듈 객체입니다.
         * @param Index 처리에 사용할 인덱스입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool InsertModule(std::unique_ptr<Engine::UParticleModule> Module, Index_t Index);

        /**
         * @brief 모듈을 목록에서 빼서 돌려줍니다.
         * @return 없으면 nullptr입니다.
         * @param Module 처리에 사용할 모듈입니다.
         */
        std::unique_ptr<Engine::UParticleModule> RemoveModule(const Engine::UParticleModule* Module);

        /**
         * @brief 모듈을 이동합니다.
         * @param From 처리에 사용할 시작입니다.
         * @param To 처리에 사용할 대상입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool MoveModule(Index_t From, Index_t To);

        /**
         * @brief UpdateModuleLists()가 채운 생성 단계 모듈입니다(꺼진 모듈 포함).
         * @return 생성 모듈 목록의 주소입니다.
         */
        const Core::TArray<Engine::UParticleModule*>& GetSpawnModules() const;

        /**
         * @brief UpdateModuleLists()가 채운 갱신 단계 모듈입니다(꺼진 모듈 포함).
         * @return 갱신 모듈 목록의 주소입니다.
         */
        const Core::TArray<Engine::UParticleModule*>& GetUpdateModules() const;

        /**
         * @brief 모듈 중 첫 이벤트 Generator입니다(꺼진 것 포함). 없으면 nullptr입니다.
         * @return 이벤트 생성기의 주소입니다.
         */
        Engine::UParticleModuleEventGenerator* GetEventGenerator() const;

        /**
         * @brief 모듈 중 이벤트 Receiver입니다(꺼진 것 포함).
         * @return 이벤트 수신자 목록의 주소입니다.
         */
        const Core::TArray<Engine::UParticleModuleEventReceiverBase*>& GetEventReceivers() const;

        void Serialize(Core::FArchive& Archive) override;

    private:
        /**
         * @brief 에미터 안에서의 LOD 번호이며 에미터가 배열 순서로 맞춥니다.
         */
        Int32 mLevel{};

        /** @brief 활성화되어 있는지 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "LOD", Getter = IsEnabled, Setter = SetEnabled)
        bool mEnabled{true};

        /** @brief 파티클 LOD 레벨에서 수명을 관리하는 필수 모듈 객체입니다. */
        std::unique_ptr<Engine::UParticleModuleRequired> mRequiredModule{};

        /** @brief 파티클 LOD 레벨에서 수명을 관리하는 생성 모듈 객체입니다. */
        std::unique_ptr<Engine::UParticleModuleSpawn> mSpawnModule{};

        /** @brief 파티클 LOD 레벨에서 수명을 관리하는 타입 데이터 모듈 객체입니다. */
        std::unique_ptr<Engine::UParticleModuleTypeDataBase> mTypeDataModule{};

        /** @brief 파티클 LOD 레벨에서 사용하는 모듈 목록입니다. */
        Core::TArray<std::unique_ptr<Engine::UParticleModule>> mModules{};

        /** @brief 파티클 LOD 레벨에서 사용하는 생성 모듈 목록입니다. */
        Core::TArray<Engine::UParticleModule*> mSpawnModules{};

        /** @brief 파티클 LOD 레벨에서 사용하는 갱신 모듈 목록입니다. */
        Core::TArray<Engine::UParticleModule*> mUpdateModules{};

        /** @brief 이벤트 생성기에 접근하는 포인터입니다. */
        Engine::UParticleModuleEventGenerator* mEventGenerator{};

        /** @brief 파티클 LOD 레벨에서 사용하는 이벤트 수신자 목록입니다. */
        Core::TArray<Engine::UParticleModuleEventReceiverBase*> mEventReceivers{};
    };

}
