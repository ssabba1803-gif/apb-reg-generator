# APB Register Map Generator (apb-reg-generator)

2시트 Excel 템플릿(Address Map · Signal Connection)을 읽어 **검증**한 뒤,
**APB4(`PSTRB[3:0]`) 슬레이브 레지스터 맵의 순수 Verilog-2001 RTL**을 생성하는
완전 오프라인 데스크톱 도구다.

- C++20 / CMake / Qt 6 Quick(QML) · 다크 글래스모피즘(`#0B0B0D` + `#BFFF4A`)
- `Qt6::Core` + `Qt6::Quick`만 링크한다. Network/LLM/원격 전송 계층 없음
- 시뮬레이션·벤치·자동 검증 툴은 번들하지 않는다(검증은 사용자가 별도 진행)
- 빌드 안내: [README_BUILD.md](README_BUILD.md) · 의존성 고정: [deps/VERSIONS.md](deps/VERSIONS.md)

## 주요 기능

1. **Excel 템플릿 다운로드** — `Address Map`과 `Signal Connection` 2시트 `.xlsx`
   - `Address Map`: I2C 주소 `0~511` 고정(512행, 2~513행). 컬럼은
     `Address | Bit/Signal | Initial Value (DEC) | Initial Value (HEX) | Read Only`.
     - `Address`는 0~511이 미리 채워지고 잠금(시트 보호)된다.
     - `Initial Value (DEC)`는 기본값 `0`, 편집 가능(`0~255` 정수).
     - `Initial Value (HEX)`는 수식(`="0x"&RIGHT("0"&DEC2HEX(C2),2)`)으로 자동 계산되고
       잠긴다. **파서는 HEX 열을 믿지 않고 DEC 열만 읽어 직접 계산한다.**
     - `Read Only`는 대문자 `O`(읽기 전용) 또는 `X`(읽기/쓰기)만 허용, 기본값 `X`.
   - `Signal Connection`: `Signal Name | Bit Range | Direction`
     - `Direction`은 `input` / `output`(대소문자 정리해 소문자로 사용).
     - 부분 비트 구간 연결을 지원한다. 동일 Signal은 한 방향만 허용(혼용 오류).
     - 시트 보호는 켜져 있고 입력용 빈 셀 256행이 미리 열려 있다.
2. **파일 열기 / 드래그 앤 드롭** — `.xlsx`를 읽어 Address Map 미리보기 표로 표시
   (`DEC`와 `HEX 0x0A` 형식).
3. **모듈명 입력** — 기본값 `apb_reg_map`, 유효 Verilog 식별자
   `[A-Za-z_][A-Za-z0-9_]*` 및 예약어를 검사한다.
4. **검증 실행** — 오류를 **다건 일괄 수집**해 팝업 목록으로 보여 주고, 오류가 하나라도
   있으면 RTL 생성을 차단한다. 모든 오류에는 시트 이름 · Excel 셀 주소 ·
   I²C Address · 원인 · 조치 방법이 포함된다.
5. **RTL 생성 · 미리보기 · `.v` 저장** — 순수 Verilog-2001 코드를 미리 보고 저장한다.

## Bit/Signal 문법

형식: `[Register_Bit_Range] Signal_Name[Optional_Signal_Bit_Range]` (쉼표로 다중 필드)

- `[7:0] regA` → Signal 범위 생략 시 `[width-1:0]`, 즉 `regA[7:0]`
- `[7] regE[6], [6] regF, [5:0] regE[5:0]` → 한 주소(8비트)에 3개 필드
- `[7:0] cfgA[15:8]` → Signal의 부분 비트 구간(8비트 중 15:8)에 연결

Register 비트 범위는 0~7만 허용하며, Register 폭과 Signal 폭이 같아야 한다.

## 검증 항목 (하나라도 오류면 RTL 생성 차단)

1. `Address` 범위 `0~511` · 중복 · 변경(행 순서와 다른 값) 검출
2. 사용 주소의 `[7:0]` 8비트 완전성(누락 · 중복 · 범위 초과)
3. Signal 비트 범위 문법 / 폭 일치(Register 폭 == Signal 폭)
4. 동일 Signal의 동일 비트를 여러 주소에 중복 할당한 오류
5. 동일 Signal이 여러 주소에 분할/병합될 때 `Read Only` 일관성(모두 `O` 또는 `X`)
6. `Signal Connection`: 존재하지 않는 Signal/비트, 방향 충돌,
   **`input` 연결 비트가 `Read Only = X`인 경우 오류**
7. `Initial Value (DEC)`: 사용 중인 주소에서 공란 · 음수 · 255 초과 · 비숫자
8. `Read Only`: 대문자 `O`/`X` 외 값
9. 모듈명: 빈 값 · 식별자 규칙 위반 · Verilog 예약어

추가로 APB4 고정 포트명(`PCLK`, `PRESETn`, `PSEL`, `PENABLE`, `PWRITE`, `PADDR`,
`PWDATA`, `PSTRB`, `PRDATA`, `PREADY`, `PSLVERR`)과 같은 Signal 이름은 오류로 막는다.

## APB4 인터페이스와 주소 변환

| 포트 | 방향 | 설명 |
|---|---|---|
| `PCLK` | input | APB 클록 |
| `PRESETn` | input | active-low 비동기 리셋 |
| `PSEL`, `PENABLE`, `PWRITE` | input | APB4 제어 |
| `PADDR[8:0]` | input | byte address `0x000~0x1FC` (4바이트 정렬 word 주소) |
| `PWDATA[31:0]` | input | 쓰기 데이터 |
| `PSTRB[3:0]` | input | 바이트 레인 스트로브 |
| `PRDATA[31:0]` | output | 읽기 데이터 |
| `PREADY` | output | 항상 `1'b1` |
| `PSLVERR` | output | 항상 `1'b0` |

- 주소 변환: `APB_Address = (I2C_Address / 4) * 4`, `Byte_Lane = I2C_Address % 4`
  (I2C 512바이트 = APB 128워드, `0x000`~`0x1FC`).
- **쓰기**: `PSEL && PENABLE && PWRITE && PSTRB[lane]`일 때만 해당 바이트의
  쓰기 가능 비트(`Read Only = X`)를 `PWDATA`의 해당 레인(`PWDATA[7:0]` 등)에서 갱신한다.
  `Read Only = O` 주소와 `input` 연결 비트는 조용히 무시한다.
- **읽기**: `PSEL && !PWRITE`일 때 해당 워드의 `PRDATA`를 출력한다.
  미정의 주소는 Read `32'h0`, Write 무시.
- 리셋(`!PRESETn`) 시 각 레지스터 바이트는 `Initial Value (DEC)` 값으로 초기화된다.

## 생성 RTL 구조 (예)

```verilog
module apb_reg_map (
  input  wire        PCLK,
  ...
  input  wire [3:0]  PSTRB,
  output wire [31:0] PRDATA,
  output wire        PREADY,
  output wire        PSLVERR,
  output wire [7:0]  regA,
  output wire [6:0]  regE,
  output wire        regF,
  input  wire [15:8] cfgA
);
  reg [7:0] r_000;  // I2C 0, init 8'h00
  ...
  // APB4 write: PSTRB byte lanes; Read Only O is ignored
  always @(posedge PCLK or negedge PRESETn) begin
    if (!PRESETn) begin
      r_000 <= 8'h00;
    end
    else if (PSEL && PENABLE && PWRITE) begin
      case (PADDR)
        9'h000: begin
          if (PSTRB[0]) r_000 <= PWDATA[7:0];
        end
      endcase
    end
  end
  // Signal outputs driven from register storage
  assign regA[7] = r_000[7];
  ...
  // APB4 read: PSEL && !PWRITE; unmapped address reads 0
  assign PRDATA = rdata_mux;
  assign PREADY = 1'b1;
  assign PSLVERR = 1'b0;
endmodule
```

- 각 주소 바이트마다 `r_<I2C addr>` 저장 레지스터를 만들고, `Read Only = O` 비트는
  쓰기 마스크에서 제외한다.
- `Signal Connection`에 없는 Signal은 `output`(레지스터 출력)으로 간주한다.
- Signal 비트가 일부만 매핑되어 포트 범위 안에 비는 비트가 생기면 `1'b0`으로 구동한다.
- `input` Signal은 포트로 선언하고 읽기 경로에서 입력 비트를 직접 조합한다.

## 사용 순서

1. [템플릿 다운로드] → `apb-reg-template.xlsx` 저장.
2. Excel에서 `Address Map`의 `Bit/Signal`, `Initial Value (DEC)`, `Read Only`와
   `Signal Connection`을 채운다.
3. 앱에서 [엑셀 파일 열기] 또는 파일을 창에 끌어다 놓는다.
4. 모듈명을 확인/입력하고 [검증 실행]을 누른다. 오류가 있으면 목록을 보고 Excel을 고친다.
5. [RTL 생성] → 미리보기 확인 → [Verilog 저장]으로 `.v` 저장.

## 저장소 규칙 / 운영

- `.gitignore`는 루트 코어 덤프만 무시하도록 `/core` + `core.[0-9]*`를 쓴다
  (맨 `core`를 쓰면 `app/core/`가 통째로 무시되므로 금지).
- `.github/workflows/`는 GitHub App의 workflows 권한 문제로 저장소에 포함하지 않았다.
  CI가 필요하면 GitHub 웹 화면에서 직접 워크플로 파일을 만들어 추가한다.
- 오프라인 의존성 소스(`third_party/`)는 저장소에 올리지 않는다.
- 코드 규칙 정적 검사: `python3 scripts/verify_code_rules.py` (PASS 시 exit 0)

## 라이선스

MIT — [LICENSE](LICENSE)
