# Agent Loop Control — Custom Compression Format "tigz" Development

## Project Goal
523MB JSON 데이터셋 기준, zstd 대비 절반 속도에서 70%±2% 압축률을 달성하며,
zstd가 지원하는 전체 생태계를 커버하는 새로운 압축 포맷 개발.

## Baseline (zstd @ 523MB JSON)
| Metric | zstd 실측값 | 우리 목표 |
|--------|-----------|----------|
| Compression time | 0.56s | ≤ 1.12s |
| Decompression time | 0.57s | ≤ 1.14s |
| Compression ratio | 81.7% | 68% ~ 72% |
| Peak memory | - | ≤ 256MB |

## Success / Fail Criteria
- ✅ PASS: 압축률 68~72% AND 압축시간 ≤ 1.12s AND 해제시간 ≤ 1.14s
- ⚠️ PARTIAL: 3개 중 2개 달성
- ❌ FAIL: 2개 이상 미달

---

## Ecosystem Parity Checklist (zstd 생태계 전체 지원 필수)

### Phase E1: Core Library
- [ ] C 레퍼런스 구현 (`libtigz`)
- [ ] 공식 포맷 스펙 문서 (magic bytes, header, block format)
- [ ] 파일 확장자: `.tz`
- [ ] Media type: `application/tigz`
- [ ] Streaming API (전체 파일 메모리 로드 없이 처리)
- [ ] Dictionary 압축 지원
- [ ] 압축 레벨 조정 (최소 1~19)

### Phase E2: CLI
- [ ] `tigz` CLI 도구
- [ ] `tigz input.json -o output.json.tz` (압축)
- [ ] `tigz -d output.json.tz` (해제)
- [ ] `tigz -l` (레벨 지정)
- [ ] `tar` 통합 (`tar --tigz -cf archive.tar.tz ./dir`)
- [ ] stdin/stdout 파이프 지원

### Phase E3: HTTP / 웹 통신
- [ ] HTTP Content-Encoding 등록: `tigz`
- [ ] Accept-Encoding 협상 지원
- [ ] Nginx 모듈 (`ngx_http_tigz_module`)
- [ ] CDN 통합 가이드 (Cloudflare, AWS CloudFront)
- [ ] fallback 메커니즘 (tigz → br → gzip)

### Phase E4: OS / 커널 / 파일시스템
- [ ] Linux 커널 모듈 (btrfs, squashfs 압축 옵션)
- [ ] zram 압축 백엔드
- [ ] 커널 모듈(.ko) 압축 지원
- [ ] FreeBSD 커널 통합
- [ ] OpenZFS 압축 옵션
- [ ] Windows Explorer 네이티브 지원 (.tz 열기/풀기)

### Phase E5: 패키지 매니저 / 배포
- [ ] deb 패키지 압축 지원 (dpkg/apt)
- [ ] RPM 패키지 압축 지원 (Fedora/RHEL)
- [ ] pacman 패키지 압축 지원 (Arch Linux)
- [ ] ZIP 포맷 내 codec 등록

### Phase E6: 데이터베이스 / 스토리지
- [ ] RocksDB SST 파일 압축 플러그인
- [ ] ClickHouse 컬럼 압축 코덱
- [ ] AWS Redshift 인코딩 지원
- [ ] Hadoop/Parquet 데이터 압축 코덱
- [ ] PostgreSQL TOAST 압축 옵션

### Phase E7: 프로그래밍 언어 바인딩
- [ ] C (레퍼런스, E1에서 완료)
- [ ] Java/Kotlin: `tigz-jni`
- [ ] Python: `python-tigz`
- [ ] Go: `go-tigz`
- [ ] Rust: `tigz` crate
- [ ] Node.js: `@tigz/node`

### Phase E8: 표준화 / 문서
- [ ] RFC 초안 작성 (포맷 스펙 + media type + HTTP encoding)
- [ ] IANA media type 등록 신청
- [ ] IANA HTTP content-encoding 등록 신청
- [ ] 공식 벤치마크 페이지 (vs zstd, brotli, gzip)
- [ ] 마이그레이션 가이드 (zstd → tigz)

---

## Phase Execution Order (의존성 기반)

```
E1 (Core Library) ──→ E2 (CLI) ──→ E8 (표준화)
       │                               ↑
       ├──→ E7 (언어 바인딩) ───────────┤
       ├──→ E3 (HTTP/웹) ──────────────┤
       ├──→ E4 (OS/커널) ──────────────┤
       ├──→ E5 (패키지 매니저) ─────────┤
       └──→ E6 (데이터베이스) ──────────┘
```

- E1 완료 전에 E2~E7 진행 금지
- E2~E7은 병렬 진행 가능
- E8은 E1~E7 전체 완료 후 진행

---

## Code Quality Rules

### 구조 원칙
- 파일 하나 = 책임 하나. 300줄 초과 시 분리 필수.
- 함수 하나 = 동작 하나. 30줄 초과 시 분리 검토.
- 모든 모듈은 함수 포인터 기반 인터페이스로 교체 가능하게 설계.
- 외부 의존(메모리 할당, I/O)은 컨텍스트에 주입. 전역 상태 금지.

### 네이밍 컨벤션
- 공개 API: `tz_` 접두사 (예: `tz_compress`, `tz_create_context`)
- 내부 함수: `tz__` 더블 언더스코어 (예: `tz__match_find`)
- 타입: `tz_xxx_t` (예: `tz_context_t`, `tz_entropy_codec_t`)
- 상수/매크로: `TZ_` (예: `TZ_MAX_BLOCK_SIZE`, `TZ_VERSION`)

### 가독성 규칙
- 매직 넘버 금지. 모든 상수는 이름 부여.
- 함수 시작부에 한 줄 주석으로 "이 함수가 뭘 하는지" 명시.
- 에러 처리는 goto cleanup 패턴 사용. 중첩 if 금지.
- 공개 API 함수는 Doxygen 주석 필수.

### SOLID 체크 (매 IMPLEMENT phase 완료 시)
구현 완료 후 아래 질문에 답하고 PROGRESS.md에 기록:
1. 이 파일이 두 가지 이상의 이유로 변경될 수 있는가? → Yes면 분리
2. 새 엔트로피 코덱 추가 시 기존 코드를 수정해야 하는가? → Yes면 리팩토링
3. 함수 포인터 테이블의 아무 구현체로 교체해도 동작하는가? → No면 인터페이스 재설계
4. 사용자가 internal/ 헤더를 include해야 하는 상황이 있는가? → Yes면 API 재설계
5. 메모리 할당이나 I/O가 하드코딩되어 있는가? → Yes면 주입으로 변경

### zstd 참고 규칙
- zstd 구현을 참고하되, 반드시 따를 필요 없음
- "zstd는 이렇게 했다"를 기록하되, "우리는 이렇게 하고 그 이유는 X"를 함께 기록
- zstd보다 더 읽기 좋은 구조가 가능하면 적극적으로 다르게 설계

---

## Benchmark Check Rule
After every BENCHMARK phase, compare results against Target Metrics table.

| 상황 | 행동 |
|------|------|
| ratio < 68% | 압축 알고리즘 강화 |
| ratio > 72% | 압축 단계 간소화하여 속도 확보. 더 높은 ratio 추구 금지 |
| time > 1.12s | 병목 프로파일링 후 해당 단계 최적화 |
| time < 0.5s AND ratio < 68% | 속도 여유분을 ratio 개선에 투자 |
| time < 0.5s AND ratio ≥ 68% | 🎯 목표 초과 달성. 최적화 중단 |
| 이전 run 대비 regression | ⛔ STOP. 원인 분석 후 롤백 또는 수정 |

---

## Non-Goals (하지 않는다)
- zstd보다 높은 압축률 추구 (72% 넘으면 멈춤)
- 멀티스레드 최적화 (싱글스레드 기준으로 먼저 완성)
- 암호화 (별도 레이어)
- 아카이브 기능 (tar와 조합으로 해결)
- macOS Finder 네이티브 지원 (zstd도 미지원)
- Safari Content-Encoding 지원 (zstd도 미지원)

---

## Mandatory Loop: 매 단계 후 PROGRESS.md 업데이트

After EVERY step, IMMEDIATELY update PROGRESS.md with:
1. Phase: [E1~E8] + [RESEARCH | DESIGN | IMPLEMENT | BENCHMARK | DEBUG]
2. What was done (1-2 sentences)
3. Numbers (if BENCHMARK): compression time, decompression time, ratio, memory
4. Ecosystem coverage: "E1 ✅ E2 ✅ E3 🔧 E4 ⬜ E5 ⬜ E6 ⬜ E7 3/6 E8 ⬜"
5. SOLID check result (if IMPLEMENT): 5개 질문 답변
6. Decision: what to do next and why
7. Distance to goal: metric 부족분 + 남은 ecosystem phase 수

Do NOT proceed to the next step until documented. No exceptions.

## Decision Log
모든 설계 결정은 아래 포맷으로 기록:
- Decision: 선택한 것
- zstd reference: zstd는 이걸 어떻게 했는지 (참고만, 따를 의무 없음)
- Alternatives: 검토했지만 버린 것
- Reason: 왜 이 선택인지

## Invariants (절대 위반 금지)
- PROGRESS.md 업데이트 없이 다음 행동 금지
- 523MB Primary corpus 외의 데이터로 "성공" 판정 금지
- ratio 72% 초과 시 추가 압축 최적화 금지
- E1 미완료 상태에서 E2~E7 진행 금지
- zstd 해당 영역 분석 없이 구현 금지
- "zstd도 안 되는 것"을 Non-Goals에 없이 스킵 금지
- 파일 300줄 초과 금지. 초과 시 즉시 분리 후 다음 작업 진행
- 전역 상태(global variable) 사용 금지
