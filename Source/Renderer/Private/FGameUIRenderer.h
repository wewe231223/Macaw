/**
 * @file
 * @brief 위젯의 그리기 목록을 게임 뷰포트 렌더링으로 변환합니다.
 * @ingroup Renderer
 */

#pragma once

#include "Core/Math/FVector2.h"
#include "Core/Math/FVector4.h"
#include "Core/Types.h"
#include "RenderCore/TConstantBuffer.h"

#include <d3d11.h>
#include <wrl/client.h>
#include <span>

namespace Engine {
	struct FWidgetDrawList;
}

namespace Renderer {

	class FTextRenderer;

	// 스크린 공간 게임 UI 드로우 리스트를 그래픽스 파이프라인으로 출력하는 렌더러
	/** @brief 위젯의 그리기 목록을 게임 뷰포트 렌더링으로 변환합니다. */
	class FGameUIRenderer {
	private:
		/** @brief 게임 UI 셰이더에 업로드하는 화면과 그리기 상수입니다. */
		struct FGameUIConstants {
			/** @brief 사각형 NDC입니다. */
			FVector4 mRectNDC{};
			/** @brief UV 사각형입니다. */
			FVector4 mUVRect{};
			/** @brief 게임 UI 상수 목록에 사용하는 색상입니다. */
			FVector4 mColor{};
			/** @brief Options입니다. */
			FVector4 mOptions{};
		};

	public:
		/** @brief 게임 UI 렌더러를 기본 초기 상태로 구성합니다. */
		FGameUIRenderer();
		/** @brief 게임 UI 렌더러의 수명을 종료합니다. */
		~FGameUIRenderer();

	public:
		/**
		 * @brief 게임 UI 렌더러를 초기화합니다.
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
		 * @brief 게임 UI 렌더러를 렌더링합니다.
		 * @param Device 처리에 사용할 장치입니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param DrawList 처리에 사용할 그리기목록입니다.
		 * @param ViewportSize 처리에 사용할 뷰포트 크기입니다.
		 * @param TextRenderer 처리에 사용할 텍스트 렌더러입니다.
		 * @param BlendState 처리에 사용할 블렌딩 상태입니다.
		 * @param DepthDisabledState 처리에 사용할 깊이 비활성화 상태입니다.
		 * @return 렌더링입니다.
		 */
		Uint32 Render(ID3D11Device* Device, ID3D11DeviceContext* Context, const Engine::FWidgetDrawList& DrawList, const FVector2& ViewportSize, Renderer::FTextRenderer* TextRenderer, ID3D11BlendState* BlendState, ID3D11DepthStencilState* DepthDisabledState);
		/**
		 * @brief 리소스 바이트를 반환합니다.
		 * @return 리소스 바이트입니다.
		 */
		std::size_t GetResourceBytes() const;

	private:
		/** @brief 상수 목록입니다. */
		RenderCore::TConstantBuffer<FGameUIConstants> mConstants{};
		/** @brief 정점 셰이더입니다. */
		Microsoft::WRL::ComPtr<ID3D11VertexShader> mVertexShader{};
		/** @brief 픽셀 셰이더입니다. */
		Microsoft::WRL::ComPtr<ID3D11PixelShader> mPixelShader{};
		/** @brief 게임 UI 렌더러에 사용하는 샘플러입니다. */
		Microsoft::WRL::ComPtr<ID3D11SamplerState> mSampler{};
		/** @brief Rasterizer입니다. */
		Microsoft::WRL::ComPtr<ID3D11RasterizerState> mRasterizer{};
	};

}
