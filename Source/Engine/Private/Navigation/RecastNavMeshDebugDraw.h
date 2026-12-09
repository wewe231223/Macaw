/**
 * @file
 * @brief 내비게이션 타일과 폴리곤을 디버그 그리기 데이터로 변환합니다.
 * @ingroup Engine
 */

#pragma once

class dtNavMesh;

namespace Engine {

    class FPrimitiveDrawInterface;

    void DrawRecastNavMesh(Engine::FPrimitiveDrawInterface& DrawInterface, const dtNavMesh& Mesh);

}
