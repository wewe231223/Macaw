/**
 * @file
 * @brief 지형 높이 샘플에서 물리 충돌에 사용할 높이장을 구성합니다.
 * @ingroup Engine
 */


#pragma once

#include "CoreUObject/TObjectRef.h"
#include "Engine/Component/UPrimitiveComponent.h"

#include <memory>

#include "ULandscapeHeightfieldCollisionComponent.generated.h"

namespace Engine {

    class ALandscapeProxy;
    struct FLandscapeHeightmapRegion;
    class ULandscapeComponent;

    /** @brief 지형 높이 샘플에서 물리 충돌에 사용할 높이장을 구성합니다. */
    UCLASS()
    class ULandscapeHeightfieldCollisionComponent final : public Engine::UPrimitiveComponent {
        GENERATED_BODY()

    public:
        /** @brief 지형 높이장 충돌 컴포넌트를 기본 초기 상태로 구성합니다. */
        ULandscapeHeightfieldCollisionComponent();
        /** @brief 지형 높이장 충돌 컴포넌트의 수명을 종료합니다. */
        ~ULandscapeHeightfieldCollisionComponent() override;

    public:
        /**
         * @brief 렌더링 컴포넌트를 반환합니다.
         * @return 렌더링 컴포넌트의 주소입니다.
         */
        Engine::ULandscapeComponent* GetRenderComponent() const;
        /**
         * @brief 높이맵 영역을 반환합니다.
         * @return 높이맵 영역의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        const Engine::FLandscapeHeightmapRegion* GetHeightmapRegion() const;
        /**
         * @brief 충돌 테셀레이션 플래그를 사용하는지 확인합니다.
         * @return 충돌 테셀레이션 플래그 조건을 만족하면 true입니다.
         */
        bool UsesCollisionTessFlag() const;

        Engine::EPrimitiveType GetPrimitiveType() const override;
        const Asset::FMeshData& GetMeshData() const override;
        FBox GetWorldBounds() const override;
        bool ShouldCreateRenderState() const override;
        const PhysicsRuntime::UBodySetup* GetBodySetup() const override;

    private:
        /** @brief 지형 프록시에서 지형 높이장 충돌 컴포넌트의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class ALandscapeProxy;
        /** @brief 지형 컴포넌트에서 지형 높이장 충돌 컴포넌트의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class ULandscapeComponent;

        void OnRegister() override;
        void OnUnregister() override;
        /** @brief 높이장을 갱신합니다. */
        void RefreshHeightfield();

    private:
        /** @brief 렌더링 컴포넌트 객체를 가리키는 비소유 참조입니다. */
        UPROPERTY(Serialize)
        CoreUObject::TObjectRef<Engine::ULandscapeComponent> mRenderComponent{};

        /** @brief 지형 높이장 충돌 컴포넌트에서 수명을 관리하는 바디 설정 객체입니다. */
        std::unique_ptr<PhysicsRuntime::UBodySetup> mBodySetup{};
    };

}
