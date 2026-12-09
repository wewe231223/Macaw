/**
 * @file
 * @brief 루트 지형과 스트리밍 영역의 공용 액터 기반 및 높이맵 텍스처 캐시를 선언합니다.
 * @ingroup Engine
 */

#pragma once

#include "CoreUObject/TObjectRef.h"
#include "Engine/APartitionActor.h"
#include "Engine/Landscape/ULandscapeComponent.h"
#include "ALandscapeProxy.generated.h"

namespace Engine {

    class FLandscapeHeightmapSource;
    class ULandscapeHeightfieldCollisionComponent;

    /** @brief 지형 타일 컴포넌트와 공유 높이맵 텍스처를 관리하는 기반 액터입니다. */
    UCLASS(Abstract)
    class ALandscapeProxy : public Engine::APartitionActor {
        GENERATED_BODY()

    private:
        /** @brief 하나 이상의 타일이 공유하는 높이·법선 텍스처를 전체 지형 좌표에 배치합니다. */
        struct FHeightmapTexture {
            std::shared_ptr<Asset::UTexture2D> mTexture{}; ///< 텍스처 페이지의 공유 소유권입니다.
            std::int64_t mGlobalOriginX{}; ///< 텍스처 첫 샘플의 전체 지형 X 좌표입니다.
            std::int64_t mGlobalOriginY{}; ///< 텍스처 첫 샘플의 전체 지형 Y 좌표입니다.
            Engine::FLandscapeHeightEncoding mHeightEncoding{}; ///< 페이지 높잇값을 정수로 압축할 때 사용한 범위입니다.
        };

    public:
        /**
         * @brief 컴포넌트 목록이 비어 있으면 기본 씬 루트를 생성합니다.
         * @return 기본 루트 컴포넌트를 추가했으면 true입니다.
         */
        bool InitializeDefaultComponents() override;
        /**
         * @brief 컴포넌트를 제거합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RemoveComponent(Engine::UActorComponent* Component) override;

        /**
         * @brief 프록시에 등록된 지형 타일을 조회합니다.
         * @return 지형 컴포넌트의 비소유 객체 참조 목록입니다.
         */
        Core::TArray<CoreUObject::TObjectRef<Engine::ULandscapeComponent>> GetLandscapeComponents() const;
        /**
         * @brief 충돌 컴포넌트 목록을 반환합니다.
         * @return 충돌 컴포넌트 목록입니다.
         */
        Core::TArray<CoreUObject::TObjectRef<Engine::ULandscapeHeightfieldCollisionComponent>> GetCollisionComponents() const;

    private:
        friend class ALandscape; ///< 빌드 설정을 새 스트리밍 프록시에 복사합니다.
        friend class ALandscapeStreamingProxy; ///< 스트리밍 프록시가 기반 액터의 높이맵 관리에 접근할 수 있게 합니다.
        friend class ULandscapeComponent; ///< 타일 컴포넌트가 텍스처 영역을 획득하고 해제할 수 있게 합니다.
        /** @brief 지형 높이장 충돌 컴포넌트에서 지형 프록시의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class ULandscapeHeightfieldCollisionComponent;

        /**
         * @brief 충돌 컴포넌트를 생성합니다.
         * @param Tile 처리에 사용할 타일입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool CreateCollisionComponent(Engine::ULandscapeComponent& Tile);

        /**
         * @brief 지형 컴포넌트를 등록합니다.
         * @param Tile 처리에 사용할 타일입니다.
         */
        void RegisterLandscapeComponent(Engine::ULandscapeComponent& Tile);
        /**
         * @brief 지형 컴포넌트를 등록 해제합니다.
         * @param Tile 처리에 사용할 타일입니다.
         */
        void UnregisterLandscapeComponent(Engine::ULandscapeComponent& Tile);
        /**
         * @brief 충돌 컴포넌트를 등록합니다.
         * @param Collision 처리에 사용할 충돌입니다.
         */
        void RegisterCollisionComponent(Engine::ULandscapeHeightfieldCollisionComponent& Collision);
        /**
         * @brief 충돌 컴포넌트를 등록 해제합니다.
         * @param Collision 처리에 사용할 충돌입니다.
         */
        void UnregisterCollisionComponent(Engine::ULandscapeHeightfieldCollisionComponent& Collision);

        /**
         * @brief 지정한 타일을 포함하는 높이맵 페이지를 재사용하거나 생성합니다.
         * @param[in] TileX 전체 지형의 X 타일 좌표입니다.
         * @param[in] TileY 전체 지형의 Y 타일 좌표입니다.
         * @param[in] Quads 타일 한 변의 쿼드 수입니다.
         * @return 텍스처 참조와 샘플 범위입니다. 텍스처 준비에 실패하면 빈 영역입니다.
         */
        Engine::FLandscapeHeightmapRegion AcquireHeightmapRegion(Uint32 TileX, Uint32 TileY, Uint32 Quads);

        /**
         * @brief 높이맵 Pages를 갱신합니다.
         * @param Landscape 처리에 사용할 지형입니다.
         * @param Source 처리에 사용할 소스입니다.
         * @param MinX 처리에 사용할 최소 X입니다.
         * @param MinY 처리에 사용할 최소 Y입니다.
         * @param MaxX 처리에 사용할 최대 X입니다.
         * @param MaxY 처리에 사용할 최대 Y입니다.
         */
        void RefreshHeightmapPages(const Engine::ALandscape& Landscape, const Engine::FLandscapeHeightmapSource* Source, Int32 MinX, Int32 MinY, Int32 MaxX, Int32 MaxY);
        /** @brief 높이맵 충돌을 완료합니다. */
        void FinishHeightmapCollision();
        /** @brief 전체 지형의 SplatMap에서 지정한 타일의 가중치를 굽습니다.
         * @param TileX 처리에 사용할 타일 X입니다.
         * @param TileY 처리에 사용할 타일 Y입니다.
         * @param Quads 처리에 사용할 사각형 목록입니다.
         * @return 획득 가중치 맵입니다.
         */
        Engine::FLandscapeWeightmapData AcquireWeightmap(Uint32 TileX, Uint32 TileY, Uint32 Quads);
        /**
         * @brief 타일에서 더 이상 참조하지 않는 텍스처를 페이지 캐시에서 제거합니다.
         * @param[in] Texture 사용 여부를 확인할 높이맵 텍스처 참조입니다.
         */
        void ReleaseUnusedHeightmap(CoreUObject::TObjectRef<Asset::UTexture2D> Texture);
        /**
         * @brief 렌더 프록시가 높이맵 텍스처의 수명을 유지하도록 공유 소유권을 조회합니다.
         * @param[in] Texture 조회할 높이맵 텍스처 참조입니다.
         * @return 일치하는 페이지의 공유 포인터입니다. 캐시에 없으면 빈 포인터입니다.
         */
        std::shared_ptr<Asset::UTexture2D> RetainHeightmap(CoreUObject::TObjectRef<Asset::UTexture2D> Texture) const;

    private:
        UPROPERTY(Serialize)
        bool mFlipHeightmapY{}; ///< 페이지를 생성할 때 전체 지형의 Y축을 뒤집습니다.

        UPROPERTY(Serialize)
        bool mSetCollisionTessFlag{true}; ///< 이 프록시의 PhysX 충돌 쿼드에 사용할 대각선 방향입니다.

        /** @brief 지형 프록시에서 사용하는 지형 컴포넌트 목록입니다. */
        Core::TArray<CoreUObject::TObjectRef<Engine::ULandscapeComponent>> mLandscapeComponents{};
        /** @brief 지형 프록시에서 사용하는 충돌 컴포넌트 목록입니다. */
        Core::TArray<CoreUObject::TObjectRef<Engine::ULandscapeHeightfieldCollisionComponent>> mCollisionComponents{};
        Core::TArray<FHeightmapTexture> mHeightmaps{}; ///< 프록시의 타일들이 공유하는 높이맵 페이지 목록입니다.
    };

}
