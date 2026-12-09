/**
 * @file FParticleRenderer.h
 * @brief 스프라이트 파티클 묶음을 카메라를 향한 인스턴스 사각형으로 그립니다.
 * @ingroup Renderer
 */

#pragma once

#include "Core/Types.h"
#include "Core/Math/FMatrix.h"
#include "Core/Math/FVector4.h"
#include "Asset/UTexture2D.h"
#include "Engine/Particles/FParticleRenderData.h"
#include "RenderCore/TConstantBuffer.h"
#include "RenderCore/TStructuredBuffer.h"

#include <memory>
#include <span>

namespace Engine {
    struct FSceneView;
}

namespace Renderer {

    /**
     * @brief 에미터 하나의 스프라이트·띠 묶음을 한 번의 드로로 그립니다.
     * @details 정렬과 띠 방향은 뷰마다 여기서 정합니다. 블렌드와 깊이 상태는 호출한 패스가 설정합니다.
     *          프로젝트에 ParticleSprite.hlsl·ParticleTrail.hlsl이 없으면 그 종류는 그리지 않습니다.
     */
    class FParticleRenderer {
    private:
        /**
         * @brief ParticleSprite.hlsl의 ParticleConstants와 배치가 같아야 합니다.
         */
        struct FConstants {
        public:
            /** @brief 뷰 투영입니다. */
            FMatrix mViewProjection{};

            /** @brief 카메라 오른쪽입니다. */
            FVector4 mCameraRight{};

            /** @brief 카메라 위입니다. */
            FVector4 mCameraUp{};

            /**
             * @brief 가로 칸 수, 세로 칸 수, 1/가로, 1/세로입니다.
             */
            FVector4 mSubImageSize{1.0f, 1.0f, 1.0f, 1.0f};

            /**
             * @brief 머티리얼 기본 색이며 파티클 색에 곱합니다.
             */
            FVector4 mTint{1.0f, 1.0f, 1.0f, 1.0f};
        };

        /**
         * @brief ParticleTrail.hlsl의 FParticleTrailVertex와 배치가 같아야 합니다.
         */
        struct FTrailVertex {
        public:
            /** @brief 궤적 정점에 사용하는 위치입니다. */
            float mPosition[3]{};

            /** @brief 궤적 정점에 사용하는 U입니다. */
            float mU{};

            /** @brief 궤적 정점에 사용하는 색상입니다. */
            float mColor[4]{};

            /** @brief 궤적 정점에 사용하는 V입니다. */
            float mV{};

            /** @brief 궤적 정점에 사용하는 여백입니다. */
            float mPadding[3]{};
        };

        static_assert(sizeof(FTrailVertex) == 48);

    public:
        /** @brief 파티클 렌더러를 기본 초기 상태로 구성합니다. */
        FParticleRenderer();

        /** @brief 파티클 렌더러의 수명을 종료합니다. */
        ~FParticleRenderer();

    public:
        /**
         * @brief 상수 버퍼, 샘플러와 기본 원형 텍스처를 만듭니다.
         * @param Device 처리에 사용할 장치입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Initialize(ID3D11Device* Device);

        /**
         * @brief 셰이더 목록을 생성합니다.
         * @param Device 처리에 사용할 장치입니다.
         * @param VertexCode 처리에 사용할 정점 코드입니다.
         * @param PixelCode 처리에 사용할 픽셀 코드입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool CreateShaders(ID3D11Device* Device, std::span<const Uint8> VertexCode, std::span<const Uint8> PixelCode);

        /**
         * @brief 셰이더가 준비됐으면 true입니다.
         * @return 셰이더 목록이 있으면 true입니다.
         */
        bool HasShaders() const;

        /**
         * @brief 궤적 셰이더 목록을 생성합니다.
         * @param Device 처리에 사용할 장치입니다.
         * @param VertexCode 처리에 사용할 정점 코드입니다.
         * @param PixelCode 처리에 사용할 픽셀 코드입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool CreateTrailShaders(ID3D11Device* Device, std::span<const Uint8> VertexCode, std::span<const Uint8> PixelCode);

        /**
         * @brief 띠 묶음을 카메라를 향한 삼각형 목록으로 펼쳐 그립니다.
         * @return 그렸으면 true입니다.
         * @param Context 처리에 사용할 컨텍스트입니다.
         * @param Batch 처리에 사용할 배치입니다.
         * @param View 처리에 사용할 뷰입니다.
         */
        bool DrawTrail(ID3D11DeviceContext* Context, const Engine::FParticleTrailBatch& Batch, const Engine::FSceneView& View);

        /**
         * @brief 묶음을 뷰 기준으로 정렬해 그립니다.
         * @return 그렸으면 true입니다.
         * @param Context 처리에 사용할 컨텍스트입니다.
         * @param Batch 처리에 사용할 배치입니다.
         * @param View 처리에 사용할 뷰입니다.
         */
        bool Draw(ID3D11DeviceContext* Context, const Engine::FParticleSpriteBatch& Batch, const Engine::FSceneView& View);

        /**
         * @brief 리소스 바이트를 반환합니다.
         * @return 리소스 바이트입니다.
         */
        std::size_t GetResourceBytes() const;

    private:
        /**
         * @brief 정렬 방식에 따라 그릴 순서로 인스턴스를 mScratch에 담습니다.
         * @param Batch 처리에 사용할 배치입니다.
         * @param View 처리에 사용할 뷰입니다.
         */
        void SortInstances(const Engine::FParticleSpriteBatch& Batch, const Engine::FSceneView& View);

        /**
         * @brief 머티리얼 텍스처와 색조, 뷰 상수를 정해 공통 상태를 바인딩합니다.
         * @return 텍스처를 준비하지 못하면 false입니다.
         * @param Context 처리에 사용할 컨텍스트입니다.
         * @param Material 처리에 사용할 머티리얼입니다.
         * @param View 처리에 사용할 뷰입니다.
         * @param SubImageSize 처리에 사용할 하위 이미지 크기입니다.
         * @param Trail 궤적 여부를 지정합니다.
         */
        bool BindCommon(ID3D11DeviceContext* Context, Asset::UMaterial* Material, const Engine::FSceneView& View, const FVector4& SubImageSize, bool Trail);

        /**
         * @brief 점 목록 하나를 판 수만큼 카메라를 향한 띠로 펼쳐 mTrailScratch에 붙입니다.
         * @param Points 처리에 사용할 점 목록입니다.
         * @param Sheets 처리에 사용할 Sheets입니다.
         * @param View 처리에 사용할 뷰입니다.
         */
        void AppendStrip(std::span<const Engine::FParticleTrailPoint> Points, Uint32 Sheets, const Engine::FSceneView& View);

    private:
        /** @brief 상수 목록입니다. */
        RenderCore::TConstantBuffer<FConstants> mConstants{};

        /** @brief 인스턴스 목록입니다. */
        RenderCore::TStructuredBuffer<Engine::FParticleSpriteInstance, RenderCore::EBufferUpdate::Dynamic> mInstances{};

        /** @brief 정점 셰이더입니다. */
        Microsoft::WRL::ComPtr<ID3D11VertexShader> mVertexShader{};

        /** @brief 픽셀 셰이더입니다. */
        Microsoft::WRL::ComPtr<ID3D11PixelShader> mPixelShader{};

        /** @brief 파티클 렌더러에 사용하는 샘플러입니다. */
        Microsoft::WRL::ComPtr<ID3D11SamplerState> mSampler{};

        /**
         * @brief 머티리얼이 없을 때 쓰는 가장자리가 부드러운 흰 원입니다.
         */
        std::unique_ptr<Asset::UTexture2D> mDefaultTexture{};

        /**
         * @brief 머티리얼이 없는 띠에 쓰는, 폭 방향으로만 투명해지는 흰 띠입니다.
         */
        std::unique_ptr<Asset::UTexture2D> mDefaultTrailTexture{};

        /**
         * @brief U를 감싸는 띠 전용 샘플러입니다.
         */
        Microsoft::WRL::ComPtr<ID3D11SamplerState> mTrailSampler{};

        /** @brief 파티클 렌더러에서 사용하는 Scratch 목록입니다. */
        Core::TArray<Engine::FParticleSpriteInstance> mScratch{};

        /** @brief 파티클 렌더러에서 사용하는 정렬 키 목록입니다. */
        Core::TArray<std::pair<float, Uint32>> mSortKeys{};

        /** @brief 궤적 정점 목록입니다. */
        RenderCore::TStructuredBuffer<FTrailVertex, RenderCore::EBufferUpdate::Dynamic> mTrailVertices{};

        /** @brief 궤적 정점 셰이더입니다. */
        Microsoft::WRL::ComPtr<ID3D11VertexShader> mTrailVertexShader{};

        /** @brief 궤적 픽셀 셰이더입니다. */
        Microsoft::WRL::ComPtr<ID3D11PixelShader> mTrailPixelShader{};

        /** @brief 파티클 렌더러에서 사용하는 궤적 Scratch 목록입니다. */
        Core::TArray<FTrailVertex> mTrailScratch{};
    };

}
