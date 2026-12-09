/**
 * @file
 * @brief 머티리얼 표현식과 핀 연결을 정의하고 셰이더 생성에 사용할 연산 순서로 변환합니다.
 * @ingroup Asset
 */

#pragma once

#include "Core/Guid.h"
#include "Core/Math/FVector4.h"
#include "Core/Types.h"

namespace Asset {
    /** @brief 그래프 노드가 수행할 값 생성, 샘플링 또는 조합 연산을 구분합니다. */
    enum class EMaterialExpression : Uint32 {
        /** @brief 고정 값을 출력합니다. */
        Constant,
        /** @brief 인스턴스에서 재정의할 수 있는 실수 값을 출력합니다. */
        ScalarParameter,
        /** @brief 인스턴스에서 재정의할 수 있는 벡터를 출력합니다. */
        VectorParameter,
        /** @brief 메시의 텍스처 좌표를 출력합니다. */
        TextureCoordinate,
        /** @brief 입력 UV와 샘플러 설정으로 텍스처를 읽습니다. */
        TextureSample,
        /** @brief 두 입력 성분을 더합니다. */
        Add,
        /** @brief 두 입력 성분을 곱합니다. */
        Multiply,
        /** @brief 입력 벡터에서 지정한 성분만 선택합니다. */
        ComponentMask,
        /** @brief 샘플링할 텍스처 리소스를 참조합니다. */
        TextureObject,
        /** @brief 인스턴스에서 교체할 수 있는 텍스처 리소스를 참조합니다. */
        TextureObjectParameter
    };

    /** @brief 텍스처 샘플의 밉을 암시적으로 선택하거나 레벨, 바이어스 또는 미분값으로 지정하는 방식입니다. */
    enum class EMaterialMipMode : Uint32 {
        /** @brief 화면 공간 UV 미분으로 밉을 자동 선택합니다. */
        Automatic,
        /** @brief 입력에 지정한 밉 레벨에서 샘플링합니다. */
        Level,
        /** @brief 자동 선택한 밉 레벨에 입력 바이어스를 더합니다. */
        Bias,
        /** @brief 명시적으로 지정한 UV 미분으로 밉을 선택합니다. */
        Derivative
    };

    /** @brief 에셋의 주소 설정과 공용 래핑 또는 클램프 샘플러 중 사용할 설정을 구분합니다. */
    enum class EMaterialSamplerSource : Uint32 {
        /** @brief 텍스처 에셋의 주소 설정을 사용합니다. */
        TextureAsset,
        /** @brief 좌표 범위 밖에서 반복하는 공용 샘플러를 사용합니다. */
        Wrap,
        /** @brief 좌표를 가장자리로 제한하는 공용 샘플러를 사용합니다. */
        Clamp
    };

    /** @brief 텍스처 샘플을 색상, 마스크, 법선 중 어떤 데이터로 해석할지 지정합니다. */
    enum class EMaterialSamplerType : Uint32 {
        /** @brief 텍스처 에셋의 설정으로 데이터 해석을 결정합니다. */
        Auto,
        /** @brief 색상으로 해석할 텍스처를 사용합니다. */
        Color,
        /** @brief 선형 공간의 색상 텍스처를 사용합니다. */
        LinearColor,
        /** @brief 단일 채널의 회색조 값을 사용합니다. */
        Grayscale,
        /** @brief 채널을 선형 마스크 값으로 해석합니다. */
        Masks,
        /** @brief 텍스처 값을 법선 데이터로 해석합니다. */
        Normal
    };

    /** @brief 입력 핀에 연결된 표현식과 해당 표현식의 출력 번호입니다. */
    struct FMaterialExpressionInput {
        /** @brief 연결된 입력 소스의 표현식 식별자입니다. */
        Uint32 mExpression{};
        /** @brief 연결된 표현식에서 읽을 출력 핀의 번호입니다. */
        Uint32 mOutput{};
    };

    /** @brief 그래프 노드의 종류, 핀 연결, 상수 및 파라미터 값과 편집기 위치를 저장합니다. */
    struct FMaterialExpression {
        /** @brief 머티리얼 표현식에서 사용하는 텍스처 입력 인덱스 상수입니다. */
        static constexpr Uint32 TextureInputIndex{4};
        /** @brief 머티리얼 표현식에서 사용하는 최대 입력 목록 상수입니다. */
        static constexpr Uint32 MaxInputs{TextureInputIndex + 1};

        /**
         * @brief 노드 타입과 샘플링 설정으로 연결을 허용할 입력 핀의 비트 마스크를 계산합니다.
         * @return 연결 가능한 입력 핀의 비트 마스크입니다.
         */
        Uint32 GetInputMask() const;
        /**
         * @brief 표현식이 외부에서 재정의할 수 있는 파라미터인지 검사합니다.
         * @return 스칼라, 벡터 또는 텍스처 객체 파라미터이면 true입니다.
         */
        bool IsParameter() const;
        /**
         * @brief 표현식이 샘플링에 사용할 텍스처 객체를 제공하는지 검사합니다.
         * @return 텍스처 객체 또는 텍스처 객체 파라미터이면 true입니다.
         */
        bool IsTextureObject() const;
        /**
         * @brief 표현식의 파라미터 식별자를 반환합니다.
         * @return 저장된 파라미터 GUID가 없으면 표현식 ID에서 만든 GUID를 반환합니다.
         */
        Core::FGuid GetParameterId() const;

        /** @brief 그래프의 핀 연결에서 이 노드를 가리키는 표현식 ID입니다. */
        Uint32 mId{};
        /** @brief 머티리얼 표현식에 사용하는 타입입니다. */
        Asset::EMaterialExpression mType{};
        /** @brief 머티리얼 표현식에서 사용하는 입력 목록입니다. */
        Core::TStaticArray<Asset::FMaterialExpressionInput, MaxInputs> mInputs{};
        /** @brief 상수 또는 파라미터 노드에서 출력할 기본 벡터 값입니다. */
        FVector4 mValue{1.0f, 1.0f, 1.0f, 1.0f};
        /** @brief 표현식 값에서 사용하는 벡터 성분 수입니다. */
        Uint32 mComponents{1};
        /** @brief 컴포넌트 마스크 연산에서 선택할 성분의 비트 집합입니다. */
        Uint32 mMask{1};
        /** @brief 머티리얼 표현식에 사용하는 이름 문자열입니다. */
        Core::FString mName{};
        /** @brief 인스턴스 파라미터 재정의에 사용하는 영속 GUID입니다. */
        Core::FGuid mParameterId{Core::FGuid::Null()};
        /** @brief 텍스처 객체 또는 샘플 노드가 참조하는 에셋의 GUID입니다. */
        Core::FGuid mTexture{Core::FGuid::Null()};
        /** @brief 머티리얼 그래프 캔버스에서 표현식을 놓을 가로 좌표입니다. */
        float mX{};
        /** @brief 머티리얼 그래프 캔버스에서 표현식을 놓을 세로 좌표입니다. */
        float mY{};
        /** @brief 밉 선택 방식입니다. */
        Asset::EMaterialMipMode mMipMode{};
        /** @brief 샘플러 설정 출처입니다. */
        Asset::EMaterialSamplerSource mSamplerSource{};
        /** @brief 샘플 데이터 해석 방식입니다. */
        Asset::EMaterialSamplerType mSamplerType{};
        /** @brief 머티리얼 표현식에 사용하는 밉 값입니다. */
        float mMipValue{};
    };

    /** @brief HLSL로 변환할 연산의 입력 인덱스, 벡터 폭 및 샘플링 설정을 저장합니다. */
    struct FMaterialGraphOperation {
        /** @brief 머티리얼 그래프 연산에 사용하는 타입입니다. */
        Asset::EMaterialExpression mType{};
        /** @brief 연산 결과 벡터의 성분 개수입니다. */
        Uint32 mWidth{};
        /** @brief 연산의 첫 번째 입력을 생산한 연산 인덱스입니다. */
        Uint32 mA{};
        /** @brief 연산의 두 번째 입력을 생산한 연산 인덱스입니다. */
        Uint32 mB{};
        /** @brief 연산 종류에 따라 텍스처 슬롯, 파라미터 슬롯 또는 성분 마스크를 저장합니다. */
        Uint32 mArgument{};
        /** @brief 머티리얼 그래프 연산에 사용하는 리터럴입니다. */
        FVector4 mLiteral{};
        /** @brief 머티리얼 그래프 연산에 사용하는 표현식입니다. */
        Uint32 mExpression{};
        /** @brief 연산의 세 번째 입력을 생산한 연산 인덱스입니다. */
        Uint32 mC{};
        /** @brief 밉 선택 방식입니다. */
        Asset::EMaterialMipMode mMipMode{};
        /** @brief 샘플러 설정 출처입니다. */
        Asset::EMaterialSamplerSource mSamplerSource{};
        /** @brief 샘플 데이터 해석 방식입니다. */
        Asset::EMaterialSamplerType mSamplerType{};
    };

    /** @brief 그래프 프로그램이 샘플링할 텍스처와 파라미터 식별자를 저장합니다. */
    struct FMaterialGraphTexture {
        /**
         * @brief 색상 공간을 지원하는지 확인합니다.
         * @param SRGB 선택한 색 공간이 sRGB이면 true입니다.
         * @return 해석 방식이 자동이거나 요청한 sRGB 여부가 샘플러 타입과 일치하면 true입니다.
         */
        bool SupportsColorSpace(bool SRGB) const;

        /** @brief GUID입니다. */
        Core::FGuid mGuid{Core::FGuid::Null()};
        /** @brief 머티리얼 그래프 텍스처에 사용하는 표현식입니다. */
        Uint32 mExpression{};
        /** @brief 샘플 데이터 해석 방식입니다. */
        Asset::EMaterialSamplerType mSamplerType{};
        /** @brief 유효한 텍스처 바인딩을 요구하는 샘플인지 나타냅니다. */
        bool mRequiresTexture{};
        /** @brief 파라미터 식별자입니다. */
        Core::FGuid mParameterId{Core::FGuid::Null()};
        /** @brief 머티리얼 그래프 텍스처에 사용하는 파라미터 이름 문자열입니다. */
        Core::FString mParameterName{};
    };

    /** @brief 셰이더에 전달할 파라미터의 식별자, 타입과 기본값을 저장합니다. */
    struct FMaterialGraphParameter {
        /** @brief 식별자입니다. */
        Core::FGuid mId{Core::FGuid::Null()};
        /** @brief 머티리얼 그래프 파라미터에 사용하는 이름 문자열입니다. */
        Core::FString mName{};
        /** @brief 머티리얼 그래프 파라미터에 사용하는 타입입니다. */
        Asset::EMaterialExpression mType{};
        /** @brief 기본 값입니다. */
        FVector4 mDefaultValue{};
    };

    /** @brief 머티리얼 출력까지 평가할 연산과 파라미터 및 리소스 바인딩을 저장합니다. */
    struct FMaterialGraphProgram {
        /** @brief 선행 연산의 출력을 이후 연산에서 참조할 수 있도록 의존성 순서로 정렬한 목록입니다. */
        Core::TArray<Asset::FMaterialGraphOperation> mOperations{};
        /** @brief 머티리얼 그래프 프로그램에서 사용하는 파라미터 목록입니다. */
        Core::TArray<Asset::FMaterialGraphParameter> mParameters{};
        /** @brief 머티리얼 그래프 프로그램에서 사용하는 텍스처 목록입니다. */
        Core::TArray<Asset::FMaterialGraphTexture> mTextures{};
        /** @brief 그래프의 코드 생성을 구별하는 셰이더 캐시 키입니다. */
        Core::FString mCodeKey{};
        /** @brief 기본색 출력에 연결된 연산 인덱스입니다. */
        Uint32 mBaseColor{};
        /** @brief 발광 출력에 연결된 연산 인덱스입니다. */
        Uint32 mEmissive{};
        /** @brief 노멀 출력에 연결된 연산 인덱스입니다. */
        Uint32 mNormal{};
    };

    /** @brief 머티리얼 표현식과 핀 연결을 정의하고 셰이더 생성에 사용할 연산 순서로 변환합니다. */
    struct FMaterialGraph {
        /** @brief 머티리얼 그래프에서 사용하는 출력 식별자 상수입니다. */
        static constexpr Uint32 OutputId{0};
        /** @brief 머티리얼 그래프에서 사용하는 최대 표현식 목록 상수입니다. */
        static constexpr Uint32 MaxExpressions{128};
        /** @brief 머티리얼 그래프에서 사용하는 최대 파라미터 목록 상수입니다. */
        static constexpr Uint32 MaxParameters{16};
        /** @brief 머티리얼 그래프에서 사용하는 최대 텍스처 목록 상수입니다. */
        static constexpr Uint32 MaxTextures{8};
        /** @brief 머티리얼 그래프에서 사용하는 파라미터 슬롯 상수입니다. */
        static constexpr Uint32 ParameterSlot{7};
        /** @brief 머티리얼 그래프에서 사용하는 텍스처 슬롯 상수입니다. */
        static constexpr Uint32 TextureSlot{24};
        /** @brief 머티리얼 그래프에서 사용하는 제한 샘플러 슬롯 상수입니다. */
        static constexpr Uint32 ClampSamplerSlot{2};
        /** @brief 머티리얼 그래프에서 사용하는 텍스처 샘플러 슬롯 상수입니다. */
        static constexpr Uint32 TextureSamplerSlot{ClampSamplerSlot + 1};

        /**
         * @brief 출력에서 역으로 입력 연결을 추적하고 HLSL 생성에 사용할 연산 순서와 바인딩을 구성합니다.
         * @param Program 처리에 사용할 프로그램입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @param ErrorExpression 빌드 오류와 연결할 표현식의 식별자를 돌려받습니다.
         * @return 그래프가 유효하여 프로그램을 구성했으면 true입니다.
         */
        bool Build(Asset::FMaterialGraphProgram& Program, Core::FString& Error, Uint32& ErrorExpression) const;
        /**
         * @brief 텍스처 샘플의 텍스처 입력에 연결된 텍스처 객체 표현식을 찾습니다.
         * @param Expression 처리에 사용할 표현식입니다.
         * @return 연결을 해석한 표현식의 비소유 주소이며 사용할 소스가 없으면 nullptr입니다.
         */
        const Asset::FMaterialExpression* GetTextureSource(const Asset::FMaterialExpression& Expression) const;

        /** @brief 머티리얼 그래프에서 사용하는 표현식 목록입니다. */
        Core::TArray<Asset::FMaterialExpression> mExpressions{};
        /** @brief 머티리얼 기본색 출력을 공급하는 그래프 연결입니다. */
        Asset::FMaterialExpressionInput mBaseColor{};
        /** @brief 머티리얼 발광 출력을 공급하는 그래프 연결입니다. */
        Asset::FMaterialExpressionInput mEmissive{};
        /** @brief 머티리얼 노멀 출력을 공급하는 그래프 연결입니다. */
        Asset::FMaterialExpressionInput mNormal{};
        /** @brief 그래프 캔버스의 머티리얼 출력 노드 가로 위치입니다. */
        float mOutputX{450.0f};
        /** @brief 그래프 캔버스의 머티리얼 출력 노드 세로 위치입니다. */
        float mOutputY{100.0f};
        /** @brief 머티리얼 렌더링에서 폴리곤 뒷면도 그릴지 지정합니다. */
        bool mTwoSided{};
    };
}
