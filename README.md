<h1 align="center">Macaw</h1>

<p align="center"><strong>C++20과 Direct3D 11로 만든 Windows x64용 3D 게임 엔진</strong></p>

<p align="center">
  <a href="#시작하기">시작하기</a> ·
  <a href="https://wewe231223.github.io/Macaw/">엔진 구조</a> ·
  <a href="https://wewe231223.github.io/Macaw/api/index.html">API 레퍼런스</a> ·
  <a href="https://github.com/wewe231223/Macaw/issues">이슈</a>
</p>

<p align="center">
  <a href="https://github.com/wewe231223/Macaw/actions/workflows/Build.yml"><img alt="Macaw 빌드 상태" src="https://github.com/wewe231223/Macaw/actions/workflows/Build.yml/badge.svg"></a>
</p>

<p align="center">
  <img src="Templates/ThirdPerson/Preview.png" width="820" alt="계단과 경사로 앞에 서 있는 3인칭 캐릭터"><br>
  <sub>Third Person 템플릿의 시작 레벨</sub>
</p>

Macaw에서는 레벨을 구성하고 Lua로 게임플레이를 작성한 뒤 에디터 안에서 플레이할 수 있습니다. 프로젝트는 독립 실행형 Windows 게임으로 패키징할 수 있습니다.

## 주요 기능

- **레벨 편집** — 뷰포트에서 액터를 배치하고 컴포넌트 속성을 편집합니다. 콘텐츠 브라우저에서 에셋을 관리하고 **Play**로 현재 레벨을 테스트합니다.
- **렌더링과 지형** — Direct3D 11 디퍼드 렌더링, 머티리얼 그래프, 높이맵 기반 지형의 스컬프팅과 레이어 페인팅을 지원합니다.
- **애니메이션과 이펙트** — 스켈레탈 메시, 애니메이션 그래프, 블렌드 스페이스, 파티클 에디터를 제공합니다.
- **물리와 내비게이션** — PhysX로 충돌과 강체를 시뮬레이션하고, Recast/Detour로 내비게이션 메시를 생성해 경로를 탐색합니다.
- **스크립팅과 에셋** — LuaJIT 기반 스크립팅과 에디터 내 Lua 편집을 지원합니다. OBJ·FBX 모델을 가져와 프로젝트의 `.masset` 에셋으로 저장할 수 있습니다.

## 시작하기

### 빌드 요구 사항

- 64비트 Windows와 Direct3D 11을 지원하는 GPU
- Visual Studio 2022 또는 2026의 **Desktop development with C++** 워크로드와 Windows 10 또는 11 SDK
- Git for Windows와 최초 의존성 다운로드를 위한 인터넷 연결

### 소스에서 빌드

PowerShell에서 저장소를 복제하고 빌드 환경을 준비합니다.

```powershell
git clone https://github.com/wewe231223/Macaw.git
cd Macaw
.\Build.bat -NoPause
```

`Build.bat`가 Premake를 준비하고 vcpkg 의존성을 복원한 뒤 솔루션을 생성합니다. 처음 실행할 때는 의존성 빌드에 시간이 걸릴 수 있습니다.

1. 스크립트가 출력한 솔루션을 엽니다. Visual Studio 2022에서는 `Macaw.sln`, Visual Studio 2026에서는 `Macaw.slnx`가 생성됩니다.
2. `Debug | x64` 또는 `Release | x64`를 선택해 솔루션을 빌드합니다. 실행 파일은 각각 `Binaries/Debug/Macaw.exe`와 `Binaries/Release/Macaw.exe`에 생성됩니다.
3. 시작 프로젝트를 `Macaw`로 설정하고 `F5`로 실행합니다.

### 첫 프로젝트 실행

1. 프로젝트 브라우저에서 **New Project**를 열고 **Third Person**을 선택합니다.
2. 프로젝트 이름과 저장 위치를 입력하고 **Create**를 누릅니다.
3. 에디터 상단의 **Play**를 누릅니다. `W` `A` `S` `D`로 이동하고 마우스로 카메라를 돌리며 `Space`로 점프할 수 있습니다.

템플릿 안내에는 전체 조작 목록과 Lua 컨트롤러 설정이 정리되어 있습니다. [Third Person 템플릿 안내](Templates/ThirdPerson/README.md)

## 저장소 구조

| 경로 | 내용 |
| --- | --- |
| [`Source/App`](Source/App) | 에디터 실행 진입점 |
| [`Source/Engine`](Source/Engine) | 월드, 레벨, 액터, 컴포넌트와 게임플레이 시스템 |
| [`Source/Editor`](Source/Editor) | 레벨 편집기와 에셋 편집 도구 |
| [`Source/Renderer`](Source/Renderer) · [`Engine/Shaders`](Engine/Shaders) | Direct3D 11 렌더러와 HLSL 셰이더 |
| [`Source/Asset`](Source/Asset) · [`Source/Script`](Source/Script) | 에셋 임포트 및 저장, Lua 런타임 연동 |
| [`Templates`](Templates) · [`Samples`](Samples) | 새 프로젝트 템플릿과 파티클 샘플 에셋 |

C++ 객체 수명과 포인터 사용 기준은 별도 문서에 정리되어 있습니다. [참조와 소유권 정책](Docs/ReferencePolicy.md)

## 기여하기

- 버그를 제보할 때는 재현 순서, 기대한 동작과 실제 동작, 사용한 커밋과 빌드 구성을 함께 남겨 주세요. [이슈 등록](https://github.com/wewe231223/Macaw/issues)
- 풀 리퀘스트에는 변경 목적과 검증 방법을 적어 주세요. Windows x64의 `Debug`와 `Release` 빌드는 GitHub Actions에서 확인합니다. [빌드 워크플로](.github/workflows/Build.yml)

## 라이선스

프로젝트 전체에 적용되는 라이선스는 현재 미지정 상태입니다. 외부 라이브러리에는 각 프로젝트의 라이선스가 적용됩니다. [vcpkg 의존성 목록](vcpkg.json)
