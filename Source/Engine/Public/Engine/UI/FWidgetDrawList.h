/**
 * @file
 * @brief 게임 UI의 그리기 명령과 입력 검사에 필요한 화면 정보를 수집합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector4.h"
#include "Core/Types.h"

#include <algorithm>

namespace Asset {
	class UTexture2D;
}

namespace Engine {

	// 위젯 드로우 커맨드 종류
	/** @brief 렌더러에 넘길 위젯 그리기 프리미티브의 종류입니다. */
	enum class EWidgetDrawCommandType : Uint8 {
		/** @brief 단색 사각형을 그립니다. */
		SolidRect,
		/** @brief 텍스처와 UV 범위를 사용해 사각형을 그립니다. */
		TexturedRect,
		/** @brief 글꼴 크기와 정렬을 적용해 문자열을 그립니다. */
		Text
	};

	// 텍스트 수평 정렬 방식
	/** @brief 가용 영역 안에서 텍스트를 배치할 가로 기준입니다. */
	enum class EWidgetHorizontalAlignment : Uint8 {
		/** @brief 가용 영역의 왼쪽 기준으로 콘텐츠를 정렬합니다. */
		Left,
		/** @brief 가용 영역의 중심 기준으로 콘텐츠를 정렬합니다. */
		Center,
		/** @brief 가용 영역의 오른쪽 기준으로 콘텐츠를 정렬합니다. */
		Right
	};

	// 텍스트 수직 정렬 방식
	/** @brief 가용 영역 안에서 텍스트를 배치할 세로 기준입니다. */
	enum class EWidgetVerticalAlignment : Uint8 {
		/** @brief 가용 영역의 위 기준으로 콘텐츠를 정렬합니다. */
		Top,
		/** @brief 가용 영역의 중심 기준으로 콘텐츠를 정렬합니다. */
		Center,
		/** @brief 가용 영역의 아래 기준으로 콘텐츠를 정렬합니다. */
		Bottom
	};

	// 화면 픽셀 좌표 사각형
	/** @brief 화면 픽셀 기준 위치와 크기를 가진 사각형입니다. */
	struct FWidgetRect {
		/** @brief 위젯 사각형의 X 성분입니다. */
		float mX{};
		/** @brief 위젯 사각형의 Y 성분입니다. */
		float mY{};
		/** @brief 위젯 사각형에 사용하는 너비입니다. */
		float mWidth{};
		/** @brief 위젯 사각형에 사용하는 높이입니다. */
		float mHeight{};

		/**
		 * @brief 화면 좌표가 사각형 안에 있거나 사각형의 경계에 걸쳐 있는지 검사합니다.
		 * @param PointX 검사할 위치의 X 좌표입니다.
		 * @param PointY 검사할 위치의 Y 좌표입니다.
		 * @return 가로와 세로 좌표가 모두 경계를 포함한 범위에 들어 있으면 true입니다.
		 */
		bool Contains(float PointX, float PointY) const {
			return PointX >= mX && PointX <= mX + mWidth && PointY >= mY && PointY <= mY + mHeight;
		}
	};

	// 렌더러로 전달되는 단일 위젯 드로우 명령
	/** @brief 렌더러가 게임 UI의 사각형이나 텍스트를 그리는 데 필요한 데이터입니다. */
	struct FWidgetDrawCommand {
		/** @brief 위젯 그리기 명령에 사용하는 타입입니다. */
		Engine::EWidgetDrawCommandType mType{Engine::EWidgetDrawCommandType::SolidRect};
		/** @brief 앞뒤 표시 순서입니다. */
		Int32 mZOrder{};
		/** @brief Z 순서가 같은 명령의 입력 순서를 보존하는 삽입 번호입니다. */
		Uint32 mSequence{};
		/** @brief 위젯 그리기 명령에 사용하는 사각형입니다. */
		Engine::FWidgetRect mRect{};
		/** @brief 위젯 그리기 명령에 사용하는 색상입니다. */
		FVector4 mColor{1.0f, 1.0f, 1.0f, 1.0f};
		/** @brief 텍스처 명령이 샘플링할 정규화된 UV 사각형입니다. */
		FVector4 mUVRect{0.0f, 0.0f, 1.0f, 1.0f};
		/** @brief 텍스처에 접근하는 포인터입니다. */
		Asset::UTexture2D* mTexture{};
		/** @brief 위젯 그리기 명령에 사용하는 텍스트 문자열입니다. */
		Core::FString mText{};
		/** @brief 글꼴 크기입니다. */
		float mFontSize{24.0f};
		/** @brief 가로 정렬입니다. */
		Engine::EWidgetHorizontalAlignment mHorizontalAlignment{Engine::EWidgetHorizontalAlignment::Left};
		/** @brief 세로 정렬입니다. */
		Engine::EWidgetVerticalAlignment mVerticalAlignment{Engine::EWidgetVerticalAlignment::Center};
	};

	// 한 프레임의 게임 UI 위젯 드로우 명령 목록
	/** @brief 게임 UI의 그리기 명령과 입력 검사에 필요한 화면 정보를 수집합니다. */
	struct FWidgetDrawList {
		/** @brief 모은 그리기 명령을 비우고 삽입 번호를 0으로 되돌립니다. */
		void Clear() {
			mCommands.clear();
			mNextSequence = 0u;
		}

		/**
		 * @brief 아직 그리기 명령이 등록되지 않았는지 확인합니다.
		 * @return 명령 배열이 비어 있으면 true입니다.
		 */
		bool IsEmpty() const {
			return mCommands.empty();
		}

		/**
		 * @brief 명령 목록을 반환합니다.
		 * @return 명령 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TArray<Engine::FWidgetDrawCommand>& GetCommands() const {
			return mCommands;
		}

		/**
		 * @brief 양의 면적과 표시 가능한 알파를 가진 단색 사각형을 그리기 목록에 추가합니다.
		 * @param Rect 처리에 사용할 사각형입니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 */
		void AddSolidRect(const Engine::FWidgetRect& Rect, const FVector4& Color, Int32 ZOrder) {
			if (Rect.mWidth <= 0.0f || Rect.mHeight <= 0.0f || Color.w <= 0.0001f) {
				return;
			}

			Engine::FWidgetDrawCommand Command{};
			Command.mType = Engine::EWidgetDrawCommandType::SolidRect;
			Command.mZOrder = ZOrder;
			Command.mSequence = mNextSequence++;
			Command.mRect = Rect;
			Command.mColor = Color;
			mCommands.push_back(std::move(Command));
		}

		/**
		 * @brief 사각형 그리기 명령을 추가합니다. 텍스처가 없으면 단색 명령으로 기록합니다.
		 * @param Rect 처리에 사용할 사각형입니다.
		 * @param Texture 처리에 사용할 텍스처입니다.
		 * @param UVRect 샘플링할 텍스처 UV 좌표 범위입니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 */
		void AddTexturedRect(const Engine::FWidgetRect& Rect, Asset::UTexture2D* Texture, const FVector4& UVRect, const FVector4& Color, Int32 ZOrder) {
			if (Rect.mWidth <= 0.0f || Rect.mHeight <= 0.0f || Color.w <= 0.0001f) {
				return;
			}

			Engine::FWidgetDrawCommand Command{};
			Command.mType = Texture != nullptr ? Engine::EWidgetDrawCommandType::TexturedRect : Engine::EWidgetDrawCommandType::SolidRect;
			Command.mZOrder = ZOrder;
			Command.mSequence = mNextSequence++;
			Command.mRect = Rect;
			Command.mColor = Color;
			Command.mUVRect = UVRect;
			Command.mTexture = Texture;
			mCommands.push_back(std::move(Command));
		}

		/**
		 * @brief 비어 있지 않은 텍스트를 정렬, 글꼴 크기 및 색상과 함께 그리기 명령으로 추가합니다.
		 * @param Rect 처리에 사용할 사각형입니다.
		 * @param Text 처리에 사용할 텍스트입니다.
		 * @param FontSize 처리에 사용할 글꼴 크기입니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @param HorizontalAlignment 처리에 사용할 가로 정렬입니다.
		 * @param VerticalAlignment 처리에 사용할 세로 정렬입니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 */
		void AddText(const Engine::FWidgetRect& Rect, const Core::FString& Text, float FontSize, const FVector4& Color, Engine::EWidgetHorizontalAlignment HorizontalAlignment, Engine::EWidgetVerticalAlignment VerticalAlignment, Int32 ZOrder) {
			if (Text.empty() || FontSize <= 0.0f || Color.w <= 0.0001f) {
				return;
			}

			Engine::FWidgetDrawCommand Command{};
			Command.mType = Engine::EWidgetDrawCommandType::Text;
			Command.mZOrder = ZOrder;
			Command.mSequence = mNextSequence++;
			Command.mRect = Rect;
			Command.mColor = Color;
			Command.mText = Text;
			Command.mFontSize = FontSize;
			Command.mHorizontalAlignment = HorizontalAlignment;
			Command.mVerticalAlignment = VerticalAlignment;
			mCommands.push_back(std::move(Command));
		}

		/** @brief 그리기 명령을 Z 순서로 정렬하고 같은 위치의 명령은 삽입 순서를 유지합니다. */
		void SortByZOrder() {
			std::stable_sort(mCommands.begin(), mCommands.end(), [](const Engine::FWidgetDrawCommand& Left, const Engine::FWidgetDrawCommand& Right) {
				if (Left.mZOrder != Right.mZOrder) {
					return Left.mZOrder < Right.mZOrder;
				}

				return Left.mSequence < Right.mSequence;
			});
		}

	private:
		/** @brief 위젯 그리기목록에서 사용하는 명령 목록입니다. */
		Core::TArray<Engine::FWidgetDrawCommand> mCommands{};
		/** @brief 그리기 명령을 추가할 때 다음에 부여할 삽입 번호입니다. */
		Uint32 mNextSequence{};
	};

}
