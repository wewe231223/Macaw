/**
 * @file
 * @brief 내비게이션 타일과 폴리곤을 디버그 그리기 데이터로 변환합니다.
 * @ingroup Engine
 */

#include "Navigation/RecastNavMeshDebugDraw.h"

#include "Engine/FPrimitiveDrawInterface.h"
#include "Navigation/RecastHelpers.h"

#include <recastnavigation/DebugDraw.h>
#include <recastnavigation/DetourDebugDraw.h>

/**
 * @class duDebugDraw
 * @brief Recast가 디버그 지오메트리를 전달할 때 호출하는 그리기 인터페이스입니다.
 */

namespace Engine {

    /** @brief Recast 내비게이션 메시 디버그 그리기 구현에서만 사용하는 보조 선언을 묶습니다. */
    namespace {

        /** @brief Recast 디버그 그리기 호출을 엔진의 그리기 데이터로 변환합니다. */
        class FNavMeshDebugDraw final : public duDebugDraw {
        public:
            /**
             * @brief 전달받은 그리기 인터페이스 정보로 내비게이션 메시 디버그 그리기를 초기화합니다.
             * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
             */
            explicit FNavMeshDebugDraw(Engine::FPrimitiveDrawInterface& DrawInterface);

        public:
            /**
             * @brief 이후에 전달되는 디버그 선의 깊이 쓰기 설정을 저장합니다.
             * @param State 깊이 쓰기를 활성화할지 지정합니다.
             */
            void depthMask(bool State) override;
            /**
             * @brief 텍스처 사용 요청을 받는 Recast 콜백입니다. 엔진 어댑터는 정점 색상으로 그립니다.
             * @param State Recast가 요청한 텍스처 사용 상태입니다.
             */
            void texture(bool State) override;
            /**
             * @brief 새 프리미티브 배치를 시작하며 이전에 누적한 정점 수를 비웁니다.
             * @param Primitive Recast가 제출하는 프리미티브 종류입니다.
             * @param Size 선을 그릴 때 사용할 두께입니다.
             */
            void begin(duDebugDrawPrimitives Primitive, float Size) override;
            /**
             * @brief Recast 위치와 패킹된 색을 엔진 정점으로 변환하고 완성된 선 또는 삼각형을 제출합니다.
             * @param Position Recast 좌표계의 3성분 위치입니다.
             * @param Color 8비트 RGBA 채널이 패킹된 정점 색상입니다.
             */
            void vertex(const float* Position, unsigned int Color) override;
            /**
             * @brief 내비게이션 메시 디버그 그리기의 정점 동작을 처리합니다.
             * @param X X축 값입니다.
             * @param Y Y축 값입니다.
             * @param Z Z축 값입니다.
             * @param Color 처리에 사용할 색상입니다.
             */
            void vertex(float X, float Y, float Z, unsigned int Color) override;
            /**
             * @brief 내비게이션 메시 디버그 그리기의 정점 동작을 처리합니다.
             * @param Position 처리에 사용할 위치입니다.
             * @param Color 처리에 사용할 색상입니다.
             * @param UV 처리에 사용할 UV입니다.
             */
            void vertex(const float* Position, unsigned int Color, const float* UV) override;
            /**
             * @brief 내비게이션 메시 디버그 그리기의 정점 동작을 처리합니다.
             * @param X X축 값입니다.
             * @param Y Y축 값입니다.
             * @param Z Z축 값입니다.
             * @param Color 처리에 사용할 색상입니다.
             * @param U U축 값입니다.
             * @param V V축 값입니다.
             */
            void vertex(float X, float Y, float Z, unsigned int Color, float U, float V) override;
            /** @brief 현재 프리미티브 배치를 닫고 남아 있는 정점을 버립니다. */
            void end() override;

        private:
            /** @brief 그리기 인터페이스입니다. */
            Engine::FPrimitiveDrawInterface& mDrawInterface;
            /** @brief 내비게이션 메시 디버그 그리기에서 사용하는 정점 목록입니다. */
            Core::TStaticArray<Engine::FDrawVertex, 3> mVertices{};
            /** @brief 프리미티브입니다. */
            duDebugDrawPrimitives mPrimitive{};
            /** @brief 정점 개수입니다. */
            Index_t mVertexCount{};
            /** @brief 내비게이션 메시 디버그 그리기에 사용하는 크기입니다. */
            float mSize{1.0f};
            /** @brief 깊이 쓰기 여부를 나타냅니다. */
            bool mDepthWrite{true};
        };

        FNavMeshDebugDraw::FNavMeshDebugDraw(Engine::FPrimitiveDrawInterface& DrawInterface)
			: mDrawInterface{DrawInterface} {
        }

        void FNavMeshDebugDraw::depthMask(bool State) {
            mDepthWrite = State;
        }

        void FNavMeshDebugDraw::texture(bool) {
        }

        void FNavMeshDebugDraw::begin(duDebugDrawPrimitives Primitive, float Size) {
            mPrimitive = Primitive;
            mSize = Size;
            mVertexCount = 0;
        }

        void FNavMeshDebugDraw::vertex(const float* Position, unsigned int Color) {
            if (mPrimitive != DU_DRAW_LINES && mPrimitive != DU_DRAW_TRIS) {
                return;
            }

            constexpr float ByteScale{1.0f / 255.0f};
            const FVector4 Rgba{static_cast<float>(Color & 0xffu) * ByteScale, static_cast<float>((Color >> 8) & 0xffu) * ByteScale, static_cast<float>((Color >> 16) & 0xffu) * ByteScale, static_cast<float>(Color >> 24) * ByteScale};
            const FVector DrawOffset{0.0f, 0.0f, 0.1f};
            mVertices[mVertexCount++] = {Engine::FromRecastPosition(Position) + DrawOffset, Rgba};

            if (mPrimitive == DU_DRAW_LINES && mVertexCount == 2) {
                const auto& FirstColor{mVertices[0].mColor};
                mDrawInterface.DrawLine(mVertices[0].mPosition, mVertices[1].mPosition, {FirstColor.x, FirstColor.y, FirstColor.z}, true, mSize, FirstColor.w, mDepthWrite);
                mVertexCount = 0;
            } else if (mPrimitive == DU_DRAW_TRIS && mVertexCount == 3) {
                mDrawInterface.DrawTriangle(mVertices[0], mVertices[1], mVertices[2]);
                mVertexCount = 0;
            }
        }

        void FNavMeshDebugDraw::vertex(float X, float Y, float Z, unsigned int Color) {
            const float Position[]{X, Y, Z};
            vertex(Position, Color);
        }

        void FNavMeshDebugDraw::vertex(const float* Position, unsigned int Color, const float*) {
            vertex(Position, Color);
        }

        void FNavMeshDebugDraw::vertex(float X, float Y, float Z, unsigned int Color, float, float) {
            vertex(X, Y, Z, Color);
        }

        void FNavMeshDebugDraw::end() {
            mVertexCount = 0;
        }

    }

    /**
     * @brief Recast 내비게이션 메시를 그립니다.
     * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
     * @param Mesh 처리에 사용할 메시입니다.
     */
    void DrawRecastNavMesh(Engine::FPrimitiveDrawInterface& DrawInterface, const dtNavMesh& Mesh) {
        FNavMeshDebugDraw Draw{DrawInterface};
        duDebugDrawNavMesh(&Draw, Mesh, DU_DRAWNAVMESH_COLOR_TILES | DU_DRAWNAVMESH_OFFMESHCONS);
    }

}
