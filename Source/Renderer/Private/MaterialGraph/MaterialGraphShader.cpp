/**
 * @file
 * @brief 머티리얼 그래프 연산을 HLSL로 변환하고 셰이더 리소스를 연결합니다.
 * @ingroup Renderer
 */

#include "MaterialGraphShader.h"

#include <bit>
#include <charconv>
#include <format>

using namespace Asset;

/** @brief 머티리얼 그래프 셰이더 구현에서만 사용하는 보조 선언을 묶습니다. */
namespace {
    /** @brief 머티리얼 그래프 셰이더에서 사용하는 첫 번째 연산 선 상수입니다. */
    constexpr Uint32 FirstOperationLine{1000};

    /**
     * @brief 머티리얼 그래프 셰이더의 타입 이름 동작을 처리합니다.
     * @param Width 처리에 사용할 너비입니다.
     * @return 타입 이름입니다.
     */
    Core::FString TypeName(Uint32 Width) {
        return Width == 1 ? "float" : std::format("float{}", Width);
    }

    /**
     * @brief 머티리얼 그래프 셰이더의 값 이름 동작을 처리합니다.
     * @param Index 처리에 사용할 인덱스입니다.
     * @return 값 이름입니다.
     */
    Core::FString ValueName(Uint32 Index) {
        return std::format("Value{}", Index);
    }

    /**
     * @brief 머티리얼 그래프 셰이더의 리터럴 동작을 처리합니다.
     * @param Operation 처리에 사용할 연산입니다.
     * @return 리터럴입니다.
     */
    Core::FString Literal(const FMaterialGraphOperation& Operation) {
        const auto Values{Operation.mLiteral.ToArray()};
        Core::FString Result{};

        for (Uint32 Index{}; Index < Operation.mWidth; ++Index) {
            if (Index != 0) {
                Result += ", ";
            }

            Result += std::format("asfloat(0x{:08x}u)", std::bit_cast<Uint32>(Values[Index]));
        }

        return Operation.mWidth == 1 ? Result : TypeName(Operation.mWidth) + "(" + Result + ")";
    }

    /**
     * @brief 머티리얼 그래프 셰이더의 텍스처 샘플 동작을 처리합니다.
     * @param Operation 처리에 사용할 연산입니다.
     * @return 텍스처 샘플입니다.
     */
    Core::FString TextureSample(const FMaterialGraphOperation& Operation) {
        const Core::FString Texture{std::format("GraphTexture{}", Operation.mArgument)};
        const Core::FString Sampler{Operation.mSamplerSource == EMaterialSamplerSource::Wrap ? "MaterialSampler" : Operation.mSamplerSource == EMaterialSamplerSource::Clamp ? "GraphClampSampler" : std::format("GraphSampler{}", Operation.mArgument)};
        const Core::FString UV{ValueName(Operation.mA)};
        Core::FString Sample{};

        switch (Operation.mMipMode) {
        case EMaterialMipMode::Automatic:
            Sample = std::format("{}.Sample({}, {})", Texture, Sampler, UV);
            break;
        case EMaterialMipMode::Level:
        case EMaterialMipMode::Bias:
            Sample = std::format("{}.{}({}, {}, {})", Texture, Operation.mMipMode == EMaterialMipMode::Level ? "SampleLevel" : "SampleBias", Sampler, UV, ValueName(Operation.mB));
            break;
        case EMaterialMipMode::Derivative: {
            const Core::FString DDX{Operation.mB != 0 ? ValueName(Operation.mB) : std::format("ddx({})", UV)};
            const Core::FString DDY{Operation.mC != 0 ? ValueName(Operation.mC) : std::format("ddy({})", UV)};
            Sample = std::format("{}.SampleGrad({}, {}, {}, {})", Texture, Sampler, UV, DDX, DDY);
            break;
        }
        }

        if (Operation.mSamplerType == EMaterialSamplerType::Normal) {
            return "UnpackGraphNormal(" + Sample + ")";
        }

        return Operation.mSamplerType == EMaterialSamplerType::Grayscale ? Sample + ".rrra" : Sample;
    }

    /**
     * @brief 머티리얼 그래프 셰이더를 생성합니다.
     * @param Program 처리에 사용할 프로그램입니다.
     * @param Operation 처리에 사용할 연산입니다.
     * @return 생성입니다.
     */
    Core::FString Emit(const FMaterialGraphProgram& Program, const FMaterialGraphOperation& Operation) {
        switch (Operation.mType) {
        case EMaterialExpression::Constant:
            return Literal(Operation);
        case EMaterialExpression::ScalarParameter:
            return std::format("GraphParameters[{}].x", Operation.mArgument);
        case EMaterialExpression::VectorParameter:
            return std::format("GraphParameters[{}]", Operation.mArgument);
        case EMaterialExpression::TextureCoordinate:
            return "Input.mUV";
        case EMaterialExpression::TextureSample:
            return TextureSample(Operation);
        case EMaterialExpression::Add:
            return ValueName(Operation.mA) + " + " + ValueName(Operation.mB);
        case EMaterialExpression::Multiply:
            return ValueName(Operation.mA) + " * " + ValueName(Operation.mB);
        case EMaterialExpression::ComponentMask: {
            if (Program.mOperations[Operation.mA - 1].mWidth == 1) {
                return ValueName(Operation.mA);
            }

            Core::FString Swizzle{};
            constexpr char Channels[]{"rgba"};

            for (Uint32 Index{}; Index < 4; ++Index) {
                if ((Operation.mArgument & (1u << Index)) != 0) {
                    Swizzle += Channels[Index];
                }
            }

            return ValueName(Operation.mA) + "." + Swizzle;
        }
        case EMaterialExpression::TextureObject:
        case EMaterialExpression::TextureObjectParameter:
            break;
        }

        return {};
    }

    /**
     * @brief 머티리얼 그래프 셰이더의 색상 동작을 처리합니다.
     * @param Program 처리에 사용할 프로그램입니다.
     * @param Index 처리에 사용할 인덱스입니다.
     * @return 색상입니다.
     */
    Core::FString Color(const FMaterialGraphProgram& Program, Uint32 Index) {
        const Core::FString Value{ValueName(Index)};

        return Program.mOperations[Index - 1].mWidth == 1 ? std::format("float3({}, {}, {})", Value, Value, Value) : Value;
    }
}

Core::FString Renderer::MaterialGraphShader::Generate(const FMaterialGraphProgram& Program) {
    Core::FString Source{"#include \"MaterialCommon.hlsli\"\n"};
    if (Program.mNormal != 0) {
        Source += "#define MACAW_MATERIAL_GRAPH_NORMAL 1\n";
    }

    if (!Program.mParameters.empty()) {
        Source += std::format("cbuffer MaterialGraphParameters : register(b{}) {{ float4 GraphParameters[{}]; }};\n", FMaterialGraph::ParameterSlot, FMaterialGraph::MaxParameters);
    }

    for (Index_t Index{}; Index < Program.mTextures.size(); ++Index) {
        Source += std::format("Texture2D GraphTexture{} : register(t{});\n", Index, FMaterialGraph::TextureSlot + Index);
        Source += std::format("SamplerState GraphSampler{} : register(s{});\n", Index, FMaterialGraph::TextureSamplerSlot + Index);
    }

    if (!Program.mTextures.empty()) {
        Source += std::format("SamplerState GraphClampSampler : register(s{});\n", FMaterialGraph::ClampSamplerSlot);
        Source += "float4 UnpackGraphNormal(float4 Sample) { float2 XY = Sample.xy * 2.0f - 1.0f; return float4(normalize(float3(XY, sqrt(saturate(1.0f - dot(XY, XY))))), Sample.a); }\n";
    }

    Source += std::format("void EvaluateMaterialGraph(FPixelInput Input, out float3 Base, out float3 Emissive, out float3 Normal) {{\n#line {} \"MaterialGraph\"\n", FirstOperationLine);

    for (Index_t Index{}; Index < Program.mOperations.size(); ++Index) {
        const FMaterialGraphOperation& Operation{Program.mOperations[Index]};
        Source += std::format("    {} {} = {};\n", TypeName(Operation.mWidth), ValueName(static_cast<Uint32>(Index + 1)), Emit(Program, Operation));
    }

    const Core::FString Normal{Program.mNormal != 0 ? ValueName(Program.mNormal) : "float3(0.0f, 0.0f, 1.0f)"};
    Source += std::format("    Base = {};\n    Emissive = {};\n    Normal = {};\n}}\n#include \"UberLit.hlsli\"\n", Color(Program, Program.mBaseColor), Color(Program, Program.mEmissive), Normal);

    return Source;
}

Uint32 Renderer::MaterialGraphShader::FindErrorExpression(const FMaterialGraphProgram& Program, const Core::FString& Diagnostics) {
    const auto Position{Diagnostics.find("MaterialGraph(")};

    if (Position != Core::FString::npos) {
        const char* Begin{Diagnostics.data() + Position + sizeof("MaterialGraph(") - 1};
        Uint32 Line{};
        const auto Parsed{std::from_chars(Begin, Diagnostics.data() + Diagnostics.size(), Line)};

        if (Parsed.ec == std::errc{} && Line >= FirstOperationLine && Line - FirstOperationLine < Program.mOperations.size()) {
            return Program.mOperations[Line - FirstOperationLine].mExpression;
        }
    }

    return FMaterialGraph::OutputId;
}
