# 의존성 버전 고정 표

착수 시점(2026-12-24) 기준 **권장 고정 버전**이다. 빌드 중 다운로드는 금지하며,
인터넷이 되는 PC에서 아래 태그/커밋으로 받아 `third_party/`에 복사해 반입한다.
**오프라인 재현성 원칙**: 태그만 적지 말고 실제 반입한 커밋 SHA와 내려받은 파일의
SHA-256, 반입일, 반입자, 실제 빌드에 쓴 Qt/MSVC 버전을 기록란에 함께 남긴다.
아직 확인하지 않은 실제 SHA는 추측하지 말고 `반입 시 기입`으로 표기한다.

| 라이브러리 | 용도 | 고정 버전(권장) | 라이선스 | 반입 위치 / CMake |
|---|---|---|---|---|
| OpenXLSX | Excel 읽기 (Address Map / Signal Connection) | **v0.3.2** (태그명 `v0.3.2`) | BSD-3-Clause | `third_party/OpenXLSX`, target `OpenXLSX::OpenXLSX` 또는 `OpenXLSX` |
| libxlsxwriter | Excel 템플릿 쓰기 | **v1.2.2** (ZLIB 1.2.8+ 필요) | BSD-2-Clause | `third_party/libxlsxwriter`, target `xlsxwriter` |
| Qt | GUI(Qt Quick), Core/Quick | **6.8.0 LTS** (최소 6.5, `msvc2022_64`) | LGPLv3 / 상용 | 설치본, `Qt6_DIR` |
| GoogleTest | 선택 빌드 단위 테스트 (`APB_BUILD_TESTS=ON`) | **v1.15.2** (태그 확인됨) | BSD-3-Clause | `third_party/googletest`, target `gtest_main` |
| MSVC / GCC | 컴파일러 | MSVC 2022 (VS 17, x64) / Linux GCC 13 | — | `CMakePresets.json` |

> `Qt6::Network`·LLM·원격 전송 계층은 쓰지 않는다. GUI는 `Qt6::Core` + `Qt6::Quick`을
> 필수로, QML import용 `Qt6::QuickControls2`·`Qt6::QuickDialogs2`를 있으면 링크한다.

## 반입 기록란 (반입 시 채운다)

| 라이브러리 | 반입 태그/커밋 SHA | SHA-256 | 반입일 | 반입자 | 실제 Qt/MSVC(또는 GCC) 버전 |
|---|---|---|---|---|---|
| OpenXLSX | 반입 시 기입 (`v0.3.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| libxlsxwriter | 반입 시 기입 (`v1.2.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| GoogleTest | 반입 시 기입 (`v1.15.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| Qt | 반입 시 기입 (`6.8.0` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |

## 전이 의존성 (오프라인 추가 반입 대상)

- **libxlsxwriter v1.2.2**: **ZLIB 1.2.8 이상**이 필요하다. Windows는 별도로 ZLIB를
  반입해야 한다(예: vcpkg `zlib:x64-windows`). Linux는 `zlib1g-dev`.
- **OpenXLSX v0.3.2**: pugixml / zippy / nowide가 소스에 내장되어 있어 오프라인 반입에
  유리하다. **v0.5.1**은 구성 시 의존성 다운로드(fetch)가 발생하므로 쓰지 않는다.
  v0.3.2의 `XLDocument::open`은 `std::string`(UTF-8)을 받는다.
- **GoogleTest v1.15.2**: 추가 전이 의존성 없음(자체 완결).
- **Qt 6.8.0**: Core는 코어/CLI에, Quick은 GUI 빌드(`APB_BUILD_GUI=ON`)에 필요하다.
  QuickControls2(`QtQuick.Controls`)와 QuickDialogs2(`QtQuick.Dialogs`)는 있으면 링크하고
  없으면 생략한다(없으면 GUI 실행 중 QML import 실패). 네트워크 모듈은 사용하지 않는다.

## 라이선스 주의

- Qt: LGPL 조건에 맞춰 DLL 동적 링크를 유지하고, Qt 소스 수정분은 공개한다.
- OpenXLSX / libxlsxwriter / GoogleTest는 BSD 계열이다.
