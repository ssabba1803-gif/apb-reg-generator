# 보안 안내

`apb-reg-generator`는 로컬 데스크톱 도구다. 외부로 데이터를 보내지 않는다.

## 범위

- **네트워크 없음**: Qt6::Network, HTTP 클라이언트, LLM/원격 검증 계층을 링크하지 않는다.
  `scripts/verify_code_rules.py`가 금지 토큰을 검사한다.
- **파일 접근**: 사용자가 GUI에서 선택한 `.xlsx` 파일을 읽고, 사용자가 지정한
  경로에 템플릿 `.xlsx`와 `.v` 파일을 쓴다. 그 밖의 파일은 읽거나 쓰지 않는다.
- **수식 무시**: Address Map의 `Initial Value (HEX)` 열은 Excel 수식일 뿐이며 파서는
  읽지 않는다. 항상 `Initial Value (DEC)` 열의 정수만 직접 해석한다. 따라서 템플릿의
  수식 결과나 악의적인 수식이 RTL 생성에 영향을 주지 않는다.
- **생성 코드는 순수 텍스트**: Verilog는 입력 값(식별자·숫자)을 검증한 뒤 텍스트로만
  생성하며, 생성 파일을 자동 실행하지 않는다. 신호/모듈 이름은 Verilog 식별자 규칙과
  예약어·APB 포트명 충돌 검사를 통과해야 한다.
- **시트 보호는 편의 기능**: Excel 시트 보호는 데이터 보안 경계가 아니다. 보호를
  해제하고 값을 바꾼 파일도 검증기가 다시 확인한다.

## 파일 쓰기 안전성

- 템플릿 쓰기는 ASCII 임시 파일에 먼저 완성한 뒤 최종 경로로 교체한다
  (Windows: `MoveFileExW(..., MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)`,
  Linux/macOS: `std::filesystem::rename`). 실패하면 임시 파일을 지운다.
- `.v` 저장은 `QSaveFile`로 원자적으로 쓴다.

## 알려진 한계

- Excel 시트 보호 비밀번호는 설정하지 않는다(보호만 켬).
- Windows에서 대상 폴더가 비 ASCII면 8.3 짧은 경로 → `%TEMP%` 순서로 ASCII 임시
  경로를 찾는다. 둘 다 비 ASCII이고 볼륨에서 8.3 이름이 꺼져 있으면 libxlsxwriter가
  임시 파일을 열지 못할 수 있다. 템플릿을 저장할 폴더를 ASCII 경로로 지정하면 피할 수 있다.
- OpenXLSX v0.3.2의 `.xlsx` 파서를 그대로 사용하므로, 신뢰할 수 없는 출처의 파일은
  열지 않는 것이 좋다.

취약점 제보는 이 저장소의 GitHub Issue로 해 주세요.
