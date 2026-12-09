/**
 * @file
 * @brief 머티리얼 그래프 연산을 HLSL로 변환하고 셰이더 리소스를 연결합니다.
 * @ingroup Renderer
 */

#pragma once

#include "Asset/MaterialGraph/FMaterialGraph.h"

/** @brief 머티리얼 그래프 셰이더 관련 타입과 연산을 묶습니다. */
namespace Renderer::MaterialGraphShader {
    /**
     * @brief 머티리얼 그래프 셰이더를 생성합니다.
     * @param Program 처리에 사용할 프로그램입니다.
     * @return Generate입니다.
     */
    Core::FString Generate(const Asset::FMaterialGraphProgram& Program);
    /**
     * @brief 오류 표현식을 찾습니다.
     * @param Program 처리에 사용할 프로그램입니다.
     * @param Diagnostics 처리에 사용할 진단입니다.
     * @return 오류 표현식입니다.
     */
    Uint32 FindErrorExpression(const Asset::FMaterialGraphProgram& Program, const Core::FString& Diagnostics);
}
