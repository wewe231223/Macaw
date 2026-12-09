/**
 * @file
 * @brief 뷰별 지형 렌더링에 사용할 컴포넌트 LOD를 저장합니다.
 * @ingroup Renderer
 */

#pragma once

#include "Core/FRevision.h"
#include "Core/GuidHash.h"
#include "Core/Types.h"

namespace Renderer {

    /** @brief 한 뷰에서 지형 타일에 적용할 세부 수준과 인접 정보를 담습니다. */
    struct FLandscapeTileLod {
        /** @brief Interior LOD입니다. */
        float mInteriorLod{};
        /** @brief 기준 사각형 목록입니다. */
        Uint32 mBaseQuads{};
        /** @brief 최대 LOD입니다. */
        Uint32 mMaxLod{};
        /** @brief 지형 타일 LOD에서 사용하는 Edge LOD 목록입니다. */
        Core::TStaticArray<float, 4> mEdgeLods{}; // -X, +X, -Y, +Y

        /**
         * @brief 메시 LOD를 반환합니다.
         * @return 메시 LOD입니다.
         */
        Index_t GetMeshLod() const {
            // 실수 LOD는 0 이상이므로 정수 변환으로 메시 인덱스를 구합니다.
            return static_cast<Index_t>(mInteriorLod);
        }

        // 정수 LOD가 같아도 내부나 에지의 모핑이 바뀌면 그림자 깊이가 달라집니다.
        /**
         * @brief 지형 타일 LOD의 값을 피연산자와 비교합니다.
         * @return 두 값의 비교 결과입니다.
         */
        bool operator==(const FLandscapeTileLod&) const = default;
    };

    /** @brief 뷰별 지형 렌더링에 사용할 컴포넌트 LOD를 저장합니다. */
    struct FLandscapeViewLods {
        /** @brief 기준 컴포넌트 항목을 키로 조회하는 매핑입니다. */
        Core::TMap<Core::FGuid, FLandscapeTileLod, Core::FGuidHash> mByComponent{};
        /** @brief 그림자 리비전입니다. */
        Core::FRevision mShadowRevision{};

        /**
         * @brief 지형 뷰 LOD 목록을 찾습니다.
         * @param ComponentId 처리에 사용할 컴포넌트 식별자입니다.
         * @return 검색의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        const FLandscapeTileLod* Find(const Core::FGuid& ComponentId) const {
            const auto Entry{mByComponent.find(ComponentId)};
            return Entry != mByComponent.end() ? &Entry->second : nullptr;
        }
    };

}
