# apb-reg-generator — 빌드 안내

C++20 / CMake / Qt 6 Quick(QML) 프로젝트. Windows(MSVC 2022)와 Linux(GCC)에서 같은
CMake로 빌드한다. 외부 전송 기능이 없어 Qt Core와 Quick만 사용하며, 네트워크 모듈과
런타임 DLL은 필요 없다.

## 1. 폴더 구조

```
apb-reg-generator/
  CMakeLists.txt / CMakePresets.json / README_BUILD.md
  README.md / SECURITY.md / LICENSE
  deps/VERSIONS.md
  scripts/verify_code_rules.py
  app/
    core/       (GUI를 모르는 코어)
      types/       AddressRow, FieldDef, SignalConn, ValidationError, RtlDesign,
                   MapDocument, ValidationResult, AddressConstants
      parser/      BitSignalParser, RangeUtil, ConnectionParser,
                   AddressMapReader (+ AddressSheetReader, ConnectionSheetReader,
                   XlsxCellText — OpenXLSX v0.3.2)
      validator/   MapValidator, CompletenessValidator, SignalMerger,
                   ConnectionValidator, RtlDesignBuilder, ValidationRunner,
                   IdentifierRules, VerilogKeywords
      generator/   VerilogGenerator, TemplateWriter (libxlsxwriter v1.2.2),
                   SafeFileReplace (ASCII 임시 파일 → MoveFileExW / rename)
    gui/        (main.cpp, backend/, qml/)
    tests/      (test_parser, test_validator, test_generator*,
                test_validation_extra, test_reg_rules, test_review_*, test_util.h)
  third_party/  (오프라인 반입 의존성 소스 — 저장소에 포함하지 않음)
```

## 2. 의존성 오프라인 반입 (`third_party/`)

`deps/VERSIONS.md`의 버전·라이선스 표대로 인터넷이 되는 PC에서 받아 복사한다.
**빌드 중 다운로드는 하지 않는다.**

```
third_party/
  OpenXLSX/         (BSD,  CMake 프로젝트, tag v0.3.2, target OpenXLSX::OpenXLSX/OpenXLSX)
  libxlsxwriter/    (BSD,  CMake 프로젝트, tag v1.2.2, target xlsxwriter, ZLIB 1.2.8+)
  googletest/       (BSD,  CMake 프로젝트, tag v1.15.2, target gtest_main, 선택)
```

- 의존성이 일부 없으면 해당 어댑터만 컴파일 스텁으로 빌드된다
  (`APB_HAS_XLSXWRITER`, `APB_HAS_OPENXLSX` 미정의).
  이 상태에서도 코어/테스트의 순수 로직은 빌드되지만, 실제 Excel 읽기·템플릿
  생성·GUI 실행에는 두 라이브러리가 모두 필요하다.
- Qt 6.5 이상(검증 기준 **6.8.0 LTS**, `msvc2022_64`)을 설치하고 `Qt6_DIR`를 지정한다.
  LGPL 조건에 맞춰 DLL 동적 링크를 유지한다. **Core와 Quick만 필수**다.
  QML이 `QtQuick.Controls`를 쓰므로 QuickControls2, `QtQuick.Dialogs`를 쓰므로
  QuickDialogs2가 있으면 함께 링크한다(보통 Qt 설치본에 포함). 둘이 없으면 GUI는
  빌드되지만 실행 중 QML 모듈 로드가 실패한다.

## 3. Windows MSVC 2022 빌드

```powershell
# 1) Qt 6 (msvc2022_64) 설치 후 경로 지정 (필요 시)
$env:Qt6_DIR = "C:\Qt\6.8.0\msvc2022_64\lib\cmake\Qt6"

# 2) 구성 (msvc-release 프리셋은 APB_BUILD_TESTS=ON)
cmake --preset msvc-release

# 3) 빌드
cmake --build --preset msvc-release

# 4) 테스트 (선택, GoogleTest 반입 시)
ctest --preset msvc-release --output-on-failure

# 5) 실행 파일
build\msvc-release\app\gui\Release\apb_reg_generator_gui.exe
```

`APB_BUILD_TESTS`는 기본 OFF다. 테스트를 빌드하려면 구성 단계에서
`-DAPB_BUILD_TESTS=ON`을 주거나 위 프리셋을 쓴다.

## 4. Linux GCC 빌드

```bash
sudo apt install cmake ninja-build g++ zlib1g-dev
# Qt 6 개발 패키지 (Core, Quick, QuickControls2, QuickDialogs2) 설치 후:
cmake --preset linux-gcc-release
cmake --build --preset linux-gcc-release
ctest --preset linux-gcc-release --output-on-failure
./build/linux-gcc-release/app/gui/apb_reg_generator_gui
```

## 5. Windows 한글 경로 처리

`libxlsxwriter`(C 라이브러리)는 `fopen` 계열의 ANSI 경로를 쓰므로 한글 Windows 경로에서
깨질 수 있다. 그래서 `TemplateWriter`는
1. 대상 폴더가 ASCII면 그 폴더에, 아니면 `GetShortPathNameW`로 얻은 8.3 짧은 경로
   (예: `C:\PROGRA~1`)에, 그것도 실패하면 `%TEMP%`에 ASCII 임시 파일
   `apbgen_template_<pid>_<ms>.xlsx`를 먼저 쓰고,
2. `MoveFileExW(temp, final, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)`로
   최종 경로에 교체한다.

Linux/macOS에서는 같은 폴더의 숨김 임시 파일에 쓴 뒤 `std::filesystem::rename`으로
교체한다. 실패 시 임시 파일을 지운다.

## 6. 정적 코드 규칙 검증

```bash
python3 scripts/verify_code_rules.py
```

검사 항목: 코드 파일(.h/.hpp/.cpp/.qml) 90줄 이하, 80칸 이하, `if` 중첩 금지,
모든 코드 파일의 CMakeLists 등록 일치, 모듈당 폴더 1개 구조, 금지 네트워크 토큰 0건,
`.github/workflows` 미포함, `.gitignore`의 `/core` 규칙.

## 7. 포터블 실행 폴더 만들기 (참고)

```powershell
windeployqt --qmldir app\gui\qml build\msvc-release\app\gui\Release\apb_reg_generator_gui.exe
```

`windeployqt`가 만든 폴더에 실행 파일과 Qt DLL/플러그인을 함께 zip으로 묶어 배포한다.
설정 파일이나 사용자 데이터는 소스 트리에 저장하지 않는다.
