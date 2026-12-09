/**
 * @file
 * @brief 렌더링에 사용하는 지형 섹션의 좌표와 크기를 관리합니다.
 * @ingroup Engine
 */

#include "Engine/Landscape/FLandscapeSection.h"

namespace Engine {

    FLandscapeSection::FLandscapeSection(Uint32 X, Uint32 Y)
		: mX{ X },
		  mY{ Y } {
    }

    Uint32 FLandscapeSection::GetX() const {
        return mX;
    }

    Uint32 FLandscapeSection::GetY() const {
        return mY;
    }

}
