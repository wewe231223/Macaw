/**
 * @file
 * @brief 머티리얼 노드 편집기의 작업 상태와 그래프 연결을 관리합니다.
 * @ingroup Editor
 */

#include "FMaterialGraphDocument.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

using namespace Asset;
using namespace Editor;
using namespace TGL;

/** @brief 머티리얼 그래프 문서 구현에서만 사용하는 보조 선언을 묶습니다. */
namespace {
    /** @brief 노드 편집기가 생성할 표현식의 표시 이름과 핀 구성을 담습니다. */
    struct FExpressionDefinition {
        /** @brief 이름에 접근하는 포인터입니다. */
        const char* mName{};
        /** @brief 카테고리에 접근하는 포인터입니다. */
        const char* mCategory{};
        /** @brief 입력 목록입니다. */
        Uint32 mInputs{};
        /** @brief 출력 목록입니다. */
        Uint32 mOutputs{1};
    };

    /** @brief 머티리얼 그래프 문서에서 사용하는 머티리얼 출력 상수입니다. */
    constexpr FNodeId MaterialOutput{0x80000000u};
    /** @brief 머티리얼 그래프 문서에서 사용하는 첫 번째 입력 상수입니다. */
    constexpr Uint32 FirstInput{7};
    /** @brief 머티리얼 그래프 문서에서 사용하는 머티리얼 출력 입력 목록 상수입니다. */
    constexpr Core::TStaticArray<FMaterialExpressionInput FMaterialGraph::*, 3> MaterialOutputInputs{&FMaterialGraph::mBaseColor, &FMaterialGraph::mEmissive, &FMaterialGraph::mNormal};
    /** @brief 머티리얼 그래프 문서에서 사용하는 텍스처 핀 타입 상수입니다. */
    constexpr char TexturePinType[]{"Texture2D"};
    /** @brief 머티리얼 그래프 문서에서 사용하는 텍스처 핀 색상 상수입니다. */
    constexpr Uint32 TexturePinColor{0xffd7bb78u};
    /** @brief 머티리얼 그래프 문서에서 사용하는 텍스처 샘플 입력 순서 상수입니다. */
    constexpr Core::TStaticArray<Uint32, FMaterialExpression::MaxInputs> TextureSampleInputOrder{0, FMaterialExpression::TextureInputIndex, 1, 2, 3};
    /** @brief 머티리얼 그래프 문서에서 사용하는 표현식 목록 상수입니다. */
    constexpr Core::TStaticArray<FExpressionDefinition, 10> Expressions{{
        {"Constant", "Values", 0, 1},
        {"Scalar Parameter", "Parameters", 0, 1},
        {"Vector Parameter", "Parameters", 0, 3},
        {"Texture Coordinate", "Textures", 0, 1},
        {"Texture Sample", "Textures", 2, 6},
        {"Add", "Math", 2, 1},
        {"Multiply", "Math", 2, 1},
        {"Component Mask", "Math", 1, 1},
        {"Texture Object", "Textures", 0, 1},
        {"Texture Object Parameter", "Parameters", 0, 1}
    }};
    /** @brief 머티리얼 그래프 문서에서 사용하는 마스크 목록 상수입니다. */
    constexpr Core::TStaticArray<const char*, 16> Masks{"", "R", "G", "RG", "B", "RB", "GB", "RGB", "A", "RA", "GA", "RGA", "BA", "RBA", "GBA", "RGBA"};
    /** @brief 머티리얼 그래프 문서에서 사용하는 컴포넌트 목록 상수입니다. */
    constexpr Core::TStaticArray<const char*, 4> Components{"Float", "Float2", "Float3", "Float4"};
    /** @brief 머티리얼 그래프 문서에서 사용하는 채널 목록 상수입니다. */
    constexpr Core::TStaticArray<const char*, 4> Channels{"X", "Y", "Z", "W"};
    /** @brief 머티리얼 그래프 문서에서 사용하는 밉 선택 방식 목록 상수입니다. */
    constexpr Core::TStaticArray<const char*, 4> MipModes{"Automatic", "Mip Level", "Mip Bias", "Derivative"};
    /** @brief 머티리얼 그래프 문서에서 사용하는 샘플러 설정 출처 목록 상수입니다. */
    constexpr Core::TStaticArray<const char*, 3> SamplerSources{"From Texture Asset", "Shared: Wrap", "Shared: Clamp"};
    /** @brief 머티리얼 그래프 문서에서 사용하는 샘플 데이터 해석 방식 목록 상수입니다. */
    constexpr Core::TStaticArray<const char*, 6> SamplerTypes{"Auto", "Color", "Linear Color", "Grayscale", "Masks", "Normal"};

    /**
     * @brief 표현식을 찾습니다.
     * @param Graph 처리에 사용할 그래프입니다.
     * @param Id 처리에 사용할 식별자입니다.
     * @return 표현식의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
     */
    FMaterialExpression* FindExpression(FMaterialGraph& Graph, FNodeId Id) {
        const auto Found{std::ranges::find(Graph.mExpressions, Id.Get(), &FMaterialExpression::mId)};

        return Found == Graph.mExpressions.end() ? nullptr : &*Found;
    }

    /**
     * @brief 입력을 찾습니다.
     * @param Graph 처리에 사용할 그래프입니다.
     * @param Pin 처리에 사용할 핀입니다.
     * @return 입력의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
     */
    FMaterialExpressionInput* FindInput(FMaterialGraph& Graph, const FPinRef& Pin) {
        if (Pin.mPin.Get() < FirstInput || Pin.mPin.Get() >= FirstInput + FMaterialExpression::MaxInputs) {
            return nullptr;
        }

        const auto Index{Pin.mPin.Get() - FirstInput};

        if (Pin.mNode == MaterialOutput) {
            return Index < MaterialOutputInputs.size() ? &(Graph.*MaterialOutputInputs[Index]) : nullptr;
        }

        FMaterialExpression* Expression{FindExpression(Graph, Pin.mNode)};

        return Expression != nullptr && (Expression->GetInputMask() & (1u << Index)) != 0 ? &Expression->mInputs[Index] : nullptr;
    }

    /**
     * @brief 머티리얼 그래프 문서를 검증합니다.
     * @param Graph 처리에 사용할 그래프입니다.
     * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool Validate(const FMaterialGraph& Graph, Core::FString& Error) {
        FMaterialGraphProgram Program{};
        Uint32 Expression{};

        return Graph.Build(Program, Error, Expression);
    }

    /**
     * @brief 연결 작업을 시도합니다.
     * @param Graph 처리에 사용할 그래프입니다.
     * @param From 처리에 사용할 시작입니다.
     * @param To 처리에 사용할 대상입니다.
     * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool TryConnect(FMaterialGraph& Graph, const FPinRef& From, const FPinRef& To, Core::FString& Error) {
        FMaterialExpressionInput* Target{FindInput(Graph, To)};

        if (Target == nullptr || From.mNode == MaterialOutput) {
            Error = "Connect an expression output to an input.";

            return false;
        }

        const FMaterialExpressionInput Previous{*Target};
        *Target = {static_cast<Uint32>(From.mNode.Get()), static_cast<Uint32>(From.mPin.Get())};

        if (!Validate(Graph, Error)) {
            *Target = Previous;

            return false;
        }

        return true;
    }

    /**
     * @brief 링크를 뒤에 추가합니다.
     * @param Links 처리에 사용할 링크 목록입니다.
     * @param Connection 처리에 사용할 연결입니다.
     * @param Target 처리에 사용할 대상입니다.
     * @param Index 처리에 사용할 인덱스입니다.
     */
    void AppendLink(std::vector<FLinkView>& Links, const FMaterialExpressionInput& Connection, FNodeId Target, Uint32 Index) {
        if (Connection.mExpression != 0) {
            const FLinkId Id{Target.Get() * FMaterialExpression::MaxInputs + Index + 1};
            Links.push_back({Id, FPinRef{{Connection.mExpression}, {Connection.mOutput}}, FPinRef{Target, {FirstInput + Index}}});
        }
    }

    /**
     * @brief 속성을 구성합니다.
     * @param Name 작업 대상의 이름입니다.
     * @param Value 처리에 사용할 값입니다.
     * @return 속성입니다.
     */
    FPropertyView MakeProperty(const char* Name, FPropertyValue Value) {
        FPropertyView Property{Name, Name, std::move(Value)};
        Property.mShowInNode = false;

        return Property;
    }

    /**
     * @brief 고급 속성을 구성합니다.
     * @param Name 작업 대상의 이름입니다.
     * @param Value 처리에 사용할 값입니다.
     * @return 고급 속성입니다.
     */
    FPropertyView MakeAdvancedProperty(const char* Name, FPropertyValue Value) {
        FPropertyView Property{Name, Name, std::move(Value)};
        Property.mInlineEditable = true;
        Property.mAdvanced = true;

        return Property;
    }

    /**
     * @brief 고급 Choice를 구성합니다.
     * @param Name 작업 대상의 이름입니다.
     * @param Options 처리에 사용할 Options입니다.
     * @param Selected 처리에 사용할 선택입니다.
     * @return 고급 Choice입니다.
     */
    FPropertyView MakeAdvancedChoice(const char* Name, std::span<const char* const> Options, Uint32 Selected) {
        FPropertyView Property{MakeAdvancedProperty(Name, std::string{Options[Selected]})};
        Property.mOptions.assign(Options.begin(), Options.end());

        return Property;
    }

    /**
     * @brief 노드를 구성합니다.
     * @param Expression 처리에 사용할 표현식입니다.
     * @param TextureSource 처리에 사용할 텍스처 소스입니다.
     * @return 노드입니다.
     */
    FNodeView MakeNode(const FMaterialExpression& Expression, const FMaterialExpression* TextureSource) {
        const FExpressionDefinition& Definition{Expressions[static_cast<Uint32>(Expression.mType)]};
        FNodeView Node{{Expression.mId}, {Expression.mX, Expression.mY}, Definition.mName, Expression.mName};
        const bool TextureSample{Expression.mType == EMaterialExpression::TextureSample};
        const bool TextureObject{Expression.IsTextureObject()};
        const bool TextureLinked{TextureSample && Expression.mInputs[FMaterialExpression::TextureInputIndex].mExpression != 0};
        const Uint32 InputMask{Expression.GetInputMask()};

        for (Uint32 Slot{}; Slot < FMaterialExpression::MaxInputs; ++Slot) {
            const Uint32 Index{TextureSample ? TextureSampleInputOrder[Slot] : Slot};
            if ((InputMask & (1u << Index)) == 0) {
                continue;
            }

            if (TextureSample && Index == FMaterialExpression::TextureInputIndex) {
                Node.mPins.push_back({{FirstInput + Index}, EPinDirection::Input, "Tex", TexturePinType, {}, TexturePinColor});
            } else if (TextureSample) {
                const Core::TStaticArray<const char*, 4> Names{"UVs", MipModes[static_cast<Uint32>(Expression.mMipMode)], "DDX(UVs)", "DDY(UVs)"};
                constexpr Core::TStaticArray<const char*, 4> Defaults{"UV0", "", "ddx(UVs)", "ddy(UVs)"};
                const FPropertyValue Default{Index == 1 ? FPropertyValue{static_cast<double>(Expression.mMipValue)} : FPropertyValue{std::string{Defaults[Index]}}};
                Node.mPins.push_back({{FirstInput + Index}, EPinDirection::Input, Names[Index], Index == 1 ? "Float" : "Float2", Default});
            } else {
                const char* Label{Expression.mType == EMaterialExpression::ComponentMask ? "Input" : Index == 0 ? "A" : "B"};
                const char* Default{Expression.mType == EMaterialExpression::Multiply ? "1" : "0"};
                Node.mPins.push_back({{FirstInput + Index}, EPinDirection::Input, Label, "Number", FPropertyValue{std::string{Default}}});
            }
        }

        if (Definition.mOutputs > 1) {
            Node.mPins.push_back({{1}, EPinDirection::Output, "RGB", "Float3"});
            if (TextureSample) {
                Node.mPins.push_back({{4}, EPinDirection::Output, "R", "Float", {}, 0xff5151e8u});
                Node.mPins.push_back({{5}, EPinDirection::Output, "G", "Float", {}, 0xff68ca51u});
                Node.mPins.push_back({{6}, EPinDirection::Output, "B", "Float", {}, 0xffef9a55u});
            }
            Node.mPins.push_back({{2}, EPinDirection::Output, "A", "Float"});
            Node.mPins.push_back({{3}, EPinDirection::Output, "RGBA", "Float4"});
        } else if (TextureObject) {
            Node.mPins.push_back({{1}, EPinDirection::Output, "Texture", TexturePinType, {}, TexturePinColor});
        } else {
            const char* Type{Expression.mType == EMaterialExpression::Constant ? Components[Expression.mComponents - 1] : Expression.mType == EMaterialExpression::ScalarParameter ? "Float" : Expression.mType == EMaterialExpression::TextureCoordinate ? "Float2" : "Number"};
            Node.mPins.push_back({{1}, EPinDirection::Output, "Value", Type});
        }

        if (Expression.mType == EMaterialExpression::Constant) {
            Node.mProperties.push_back(MakeAdvancedChoice("Components", Components, Expression.mComponents - 1));
        }

        if (Expression.IsParameter()) {
            Node.mProperties.push_back(MakeProperty("Name", Expression.mName));
        }

        if (Expression.mType == EMaterialExpression::Constant || Expression.mType == EMaterialExpression::ScalarParameter || Expression.mType == EMaterialExpression::VectorParameter) {
            const auto Values{Expression.mValue.ToArray()};
            const Uint32 Count{Expression.mType == EMaterialExpression::VectorParameter ? 4u : Expression.mComponents};

            for (Uint32 Index{}; Index < Count; ++Index) {
                const FPropertyValue Value{static_cast<double>(Values[Index])};
                FPropertyView Property{Expression.mType == EMaterialExpression::Constant ? MakeAdvancedProperty(Channels[Index], Value) : MakeProperty(Channels[Index], Value)};
                Property.mNumeric = FNumericEditor{0.0, 0.0, 0.01f};
                Node.mProperties.push_back(std::move(Property));
            }
        }

        if (TextureSample || TextureObject) {
            FPropertyView Property{MakeProperty("Texture", TextureSource != nullptr && TextureSource->mTexture.IsValid() ? TextureSource->mTexture.ToString() : Core::FString{})};
            Property.mCustomEditor = TextureObject ? "Texture Object" : "Texture";
            Property.mReadOnly = TextureLinked;
            Node.mProperties.push_back(std::move(Property));
        }

        if (TextureSample) {
            Node.mProperties.push_back(MakeAdvancedChoice("Mip Value Mode", MipModes, static_cast<Uint32>(Expression.mMipMode)));
            Node.mProperties.push_back(MakeAdvancedChoice("Sampler Source", SamplerSources, static_cast<Uint32>(Expression.mSamplerSource)));
        }

        if (TextureSample || TextureObject) {
            const EMaterialSamplerType SamplerType{TextureSource != nullptr ? TextureSource->mSamplerType : Expression.mSamplerType};
            FPropertyView Property{MakeAdvancedChoice("Sampler Type", SamplerTypes, static_cast<Uint32>(SamplerType))};
            Property.mReadOnly = TextureLinked;
            Node.mProperties.push_back(std::move(Property));
        }

        if (TextureSample) {
            if ((InputMask & 0b0010u) != 0 && Expression.mInputs[1].mExpression == 0) {
                FPropertyView MipValue{MakeAdvancedProperty("Mip Value", static_cast<double>(Expression.mMipValue))};
                MipValue.mNumeric = FNumericEditor{0.0, 0.0, 0.1f};
                Node.mProperties.push_back(std::move(MipValue));
            }
        }

        if (Expression.mType == EMaterialExpression::ComponentMask) {
            Node.mProperties.push_back(MakeAdvancedChoice("Channels", std::span{Masks}.subspan(1), Expression.mMask - 1));
        }

        return Node;
    }
}

FMaterialGraphDocument::FMaterialGraphDocument(const FMaterialGraph& Graph)
    : FGraphSchema{static_cast<const FGraphSnapshot&>(*this)},
      mGraph{Graph} {
    for (const FMaterialExpression& Expression : mGraph.mExpressions) {
        mNextId = std::max(mNextId, Expression.mId + 1);
    }

    Refresh();
}

const FMaterialGraph& FMaterialGraphDocument::GetGraph() const {
    return mGraph;
}

void FMaterialGraphDocument::SetDiagnostic(Uint32 Expression, const Core::FString& Error) {
    mDiagnostic = Error.empty() ? std::nullopt : std::optional<FDiagnostic>{{Expression == FMaterialGraph::OutputId ? MaterialOutput : FNodeId{Expression}, Error}};
}

std::vector<FDiagnostic> FMaterialGraphDocument::ValidateDocument(const FGraphView&) const {
    return mDiagnostic ? std::vector<FDiagnostic>{*mDiagnostic} : std::vector<FDiagnostic>{};
}

std::vector<FNodeAction> FMaterialGraphDocument::CollectNodeActions(const FGraphView&, const std::optional<FEndpoint>&, const FPinView* FromPin) const {
    if (FromPin != nullptr && FromPin->mType == TexturePinType) {
        if (FromPin->mDirection == EPinDirection::Input) {
            return {{"Texture Object", "Texture Object", "Textures"}, {"Texture Object Parameter", "Texture Object Parameter", "Parameters"}};
        }

        return {{"Texture Sample", "Texture Sample", "Textures"}};
    }

    std::vector<FNodeAction> Actions{};

    for (const FExpressionDefinition& Definition : Expressions) {
        const auto Type{static_cast<EMaterialExpression>(&Definition - Expressions.data())};
        if (FromPin == nullptr || (Type != EMaterialExpression::TextureObject && Type != EMaterialExpression::TextureObjectParameter && (FromPin->mDirection == EPinDirection::Input || Definition.mInputs != 0))) {
            Actions.push_back({Definition.mName, Definition.mName, Definition.mCategory});
        }
    }

    return Actions;
}

bool FMaterialGraphDocument::ArePinTypesCompatible(const FPinView& Output, const FPinView& Input) const {
    return (Output.mType == TexturePinType) == (Input.mType == TexturePinType);
}

FConnectionResult FMaterialGraphDocument::CheckConnectionRules(const FGraphView&, const FConnect& Connection) const {
    FMaterialGraph Candidate{mGraph};
    Core::FString Error{};

    if (!TryConnect(Candidate, std::get<FPinRef>(Connection.mFrom), std::get<FPinRef>(Connection.mTo), Error)) {
        return {EConnection::Reject, std::move(Error)};
    }

    return {EConnection::Allow};
}

FEditResult FMaterialGraphDocument::ApplyEdit(const FCreateNode& Edit) {
    const auto Definition{std::ranges::find(Expressions, Edit.mAction, &FExpressionDefinition::mName)};

    if (Definition == Expressions.end() || mGraph.mExpressions.size() >= FMaterialGraph::MaxExpressions || mNextId >= MaterialOutput.Get()) {
        return {EEditStatus::Rejected, "Cannot add more material expressions."};
    }

    FMaterialExpression Expression{};
    Expression.mId = mNextId++;
    Expression.mType = static_cast<EMaterialExpression>(Definition - Expressions.begin());
    Expression.mX = Edit.mPosition.mX;
    Expression.mY = Edit.mPosition.mY;

    if (Expression.IsParameter()) {
        Expression.mParameterId = Core::FGuid{};
        Expression.mName = "Parameter" + std::to_string(Expression.mId);

        while (std::ranges::find(mGraph.mExpressions, Expression.mName, &FMaterialExpression::mName) != mGraph.mExpressions.end()) {
            Expression.mName += "_";
        }
    }

    mGraph.mExpressions.push_back(std::move(Expression));
    const FNodeId Created{mGraph.mExpressions.back().mId};
    Core::FString Error{};

    if (Edit.mConnectFrom) {
        const FPinRef Existing{std::get<FPinRef>(*Edit.mConnectFrom)};
        const bool FromOutput{Edit.mConnectDirection == EPinDirection::Output};
        const Uint32 Count{FromOutput ? FMaterialExpression::MaxInputs : Definition->mOutputs};

        for (Uint32 Index{}; Index < Count; ++Index) {
            if (FromOutput && (mGraph.mExpressions.back().GetInputMask() & (1u << Index)) == 0) {
                continue;
            }

            const FPinRef NewPin{Created, {FromOutput ? FirstInput + Index : Index + 1}};

            if (TryConnect(mGraph, FromOutput ? Existing : NewPin, FromOutput ? NewPin : Existing, Error)) {
                Error.clear();

                break;
            }
        }
    }

    return {EEditStatus::Applied, std::move(Error), Created};
}

FEditResult FMaterialGraphDocument::ApplyEdit(const FConnect& Edit) {
    Core::FString Error{};

    if (!TryConnect(mGraph, std::get<FPinRef>(Edit.mFrom), std::get<FPinRef>(Edit.mTo), Error)) {
        return {EEditStatus::Rejected, std::move(Error)};
    }

    return {EEditStatus::Applied};
}

FEditResult FMaterialGraphDocument::ApplyEdit(const FMoveNodes& Edit) {
    for (const FMoveNode& Move : Edit.mMoves) {
        if (Move.mNode == MaterialOutput) {
            mGraph.mOutputX = Move.mPosition.mX;
            mGraph.mOutputY = Move.mPosition.mY;
        } else if (FMaterialExpression* Expression{FindExpression(mGraph, Move.mNode)}) {
            Expression->mX = Move.mPosition.mX;
            Expression->mY = Move.mPosition.mY;
        }
    }

    return {EEditStatus::Applied};
}

FEditResult FMaterialGraphDocument::ApplyEdit(const FDeleteSelection& Edit) {
    const FGraphView View{ReadView()};

    for (const FSelectionItem& Item : Edit.mItems) {
        if (const auto* LinkId{std::get_if<FLinkId>(&Item)}) {
            if (const FLinkView* Link{FindLink(View, *LinkId)}) {
                if (FMaterialExpressionInput* Target{FindInput(mGraph, std::get<FPinRef>(Link->mTo))}) {
                    *Target = {};
                }
            }
        }
    }

    for (const FSelectionItem& Item : Edit.mItems) {
        const auto* NodeId{std::get_if<FNodeId>(&Item)};

        if (NodeId == nullptr || *NodeId == MaterialOutput) {
            continue;
        }

        for (const auto Input : MaterialOutputInputs) {
            auto& Output{mGraph.*Input};
            if (Output.mExpression == NodeId->Get()) {
                Output = {};
            }
        }

        for (FMaterialExpression& Expression : mGraph.mExpressions) {
            for (FMaterialExpressionInput& Input : Expression.mInputs) {
                if (Input.mExpression == NodeId->Get()) {
                    Input = {};
                }
            }
        }

        std::erase_if(mGraph.mExpressions, [NodeId](const FMaterialExpression& Expression) {
            return Expression.mId == NodeId->Get();
        });
    }

    return {EEditStatus::Applied};
}

FEditResult FMaterialGraphDocument::ApplyEdit(const FSetProperty& Edit) {
    const FNodeId Node{std::get<FNodeId>(Edit.mItem)};

    if (Node == MaterialOutput) {
        mGraph.mTwoSided = std::get<bool>(Edit.mValue);

        return {EEditStatus::Applied};
    }

    FMaterialExpression* Expression{FindExpression(mGraph, Node)};
    FMaterialExpression Updated{*Expression};

    if (Edit.mKey == "Name") {
        Updated.mName = std::get<std::string>(Edit.mValue);
    } else if (Edit.mKey == "Components") {
        const auto Found{std::ranges::find(Components, std::get<std::string>(Edit.mValue))};
        Updated.mComponents = static_cast<Uint32>(Found - Components.begin() + 1);
    } else if (Edit.mKey == "Channels") {
        const auto Found{std::ranges::find(Masks, std::get<std::string>(Edit.mValue))};
        Updated.mMask = static_cast<Uint32>(Found - Masks.begin());
    } else if (Edit.mKey == "Mip Value Mode") {
        const auto Found{std::ranges::find(MipModes, std::get<std::string>(Edit.mValue))};
        Updated.mMipMode = static_cast<EMaterialMipMode>(Found - MipModes.begin());
    } else if (Edit.mKey == "Sampler Source") {
        const auto Found{std::ranges::find(SamplerSources, std::get<std::string>(Edit.mValue))};
        Updated.mSamplerSource = static_cast<EMaterialSamplerSource>(Found - SamplerSources.begin());
    } else if (Edit.mKey == "Sampler Type") {
        const auto Found{std::ranges::find(SamplerTypes, std::get<std::string>(Edit.mValue))};
        Updated.mSamplerType = static_cast<EMaterialSamplerType>(Found - SamplerTypes.begin());
    } else if (Edit.mKey == "Mip Value") {
        const double Value{std::get<double>(Edit.mValue)};
        if (!std::isfinite(Value) || std::abs(Value) > std::numeric_limits<float>::max()) {
            return {EEditStatus::Rejected, "Enter a finite mip value."};
        }

        Updated.mMipValue = static_cast<float>(Value);
    } else if (Edit.mKey == "Texture") {
        const std::string& Guid{std::get<std::string>(Edit.mValue)};
        Updated.mTexture = Core::FGuid::Null();

        if (!Guid.empty() && !Core::FGuid::Parse(Guid, Updated.mTexture)) {
            return {EEditStatus::Rejected, "Invalid texture reference."};
        }
    } else {
        const auto Found{std::ranges::find(Channels, Edit.mKey)};
        const double Value{std::get<double>(Edit.mValue)};

        if (Found == Channels.end() || !std::isfinite(Value) || std::abs(Value) > std::numeric_limits<float>::max()) {
            return {EEditStatus::Rejected, "Enter a finite float value."};
        }

        auto Values{Updated.mValue.ToArray()};
        Values[Found - Channels.begin()] = static_cast<float>(Value);
        Updated.mValue = {Values[0], Values[1], Values[2], Values[3]};
    }

    std::swap(*Expression, Updated);
    Core::FString Error{};

    if (!Validate(mGraph, Error)) {
        std::swap(*Expression, Updated);

        return {EEditStatus::Rejected, std::move(Error)};
    }

    return {EEditStatus::Applied};
}

FEditResult FMaterialGraphDocument::ApplyEdit(const FDisconnectInputs& Edit) {
    if (Edit.mNode == MaterialOutput) {
        for (const auto Input : MaterialOutputInputs) {
            mGraph.*Input = {};
        }
    } else if (FMaterialExpression* Expression{FindExpression(mGraph, Edit.mNode)}) {
        Expression->mInputs = {};
    }

    return {EEditStatus::Applied};
}

void FMaterialGraphDocument::Refresh() {
    std::vector<FNodeView> Nodes{};
    std::vector<FLinkView> Links{};
    FNodeView Output{MaterialOutput, {mGraph.mOutputX, mGraph.mOutputY}, "Material Output"};
    Output.mDeletable = false;
    Output.mPins.push_back({{FirstInput}, EPinDirection::Input, "Base Color", "Float3", FPropertyValue{std::string{"White"}}});
    Output.mPins.push_back({{FirstInput + 1}, EPinDirection::Input, "Emissive", "Float3", FPropertyValue{std::string{"Black"}}});
    Output.mPins.push_back({{FirstInput + 2}, EPinDirection::Input, "Normal", "Float3", FPropertyValue{std::string{"Vertex Normal"}}});
    Output.mProperties.push_back(MakeProperty("Two Sided", mGraph.mTwoSided));
    Nodes.push_back(std::move(Output));
    for (Uint32 Index{}; Index < MaterialOutputInputs.size(); ++Index) {
        AppendLink(Links, mGraph.*MaterialOutputInputs[Index], MaterialOutput, Index);
    }

    for (const FMaterialExpression& Expression : mGraph.mExpressions) {
        Nodes.push_back(MakeNode(Expression, mGraph.GetTextureSource(Expression)));
        const Uint32 InputMask{Expression.GetInputMask()};

        for (Uint32 Index{}; Index < Expression.mInputs.size(); ++Index) {
            if ((InputMask & (1u << Index)) != 0) {
                AppendLink(Links, Expression.mInputs[Index], {Expression.mId}, Index);
            }
        }
    }

    Replace(std::move(Nodes), std::move(Links));
}
