/**
 * @file
 * @brief 프리미티브 장면 프록시의 기본 정점 팩터리와 소멸 동작을 정의합니다.
 * @ingroup Engine
 */

#include "Engine/FPrimitiveSceneProxy.h"

using namespace Engine;

FPrimitiveSceneProxy::~FPrimitiveSceneProxy() = default;

EVertexFactoryType FPrimitiveSceneProxy::GetVertexFactoryType() const {
    return EVertexFactoryType::Static;
}

