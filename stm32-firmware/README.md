# STM32F407 LED Toggle with Timer Interrupt

## 프로젝트 개요

이 프로젝트는 STM32F407 마이크로컨트롤러에서 타이머 인터럽트를 사용하여 LED를 200ms 주기로 토글하는 펌웨어입니다.

### 주요 특징

- **타이머 인터럽트 기반**: TIM2를 사용하여 정확한 200ms 주기 생성
- **메인 루프 독립적**: LED 토글이 메인 루프의 영향을 받지 않음
- **HAL 라이브러리 사용**: STM32 HAL을 사용하여 이식성과 가독성 향상

## 하드웨어 구성

- **MCU**: STM32F407VGT6
- **LED**: PD12 (STM32F407 Discovery 보드의 녹색 LED)
- **타이머**: TIM2
- **클럭 설정**: 168MHz (HSE 8MHz + PLL)

## 동작 원리

### 1. 타이머 설정 (TIM2)

```
시스템 클럭: 168MHz
APB1 클럭: 42MHz
TIM2 클럭: 84MHz (APB1 × 2)

Prescaler: 84 - 1 = 83
→ 타이머 클럭: 84MHz / 84 = 1MHz

Period: 200,000 - 1 = 199,999
→ 인터럽트 주기: 1MHz / 200,000 = 5Hz (200ms)
```

### 2. 인터럽트 처리

```c
// 200ms마다 TIM2_IRQHandler 호출
void TIM2_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim2);
    // → HAL_TIM_PeriodElapsedCallback() 호출
}

// 콜백 함수에서 LED 토글
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
    }
}
```

### 3. 메인 루프 독립성

메인 루프에서 어떤 작업을 수행하더라도 LED는 정확히 200ms마다 토글됩니다:

```c
while (1)
{
    // 메인 루프에서 다른 작업 수행
    // - 센서 데이터 읽기
    // - 통신 처리
    // - 계산 작업
    // 등등... LED 토글과 완전히 독립적
}
```

## 프로젝트 구조

```
stm32-firmware/
├── Core/
│   ├── Inc/
│   │   ├── main.h                      # 메인 헤더 파일
│   │   ├── stm32f4xx_it.h             # 인터럽트 핸들러 선언
│   │   └── stm32f4xx_hal_conf.h       # HAL 설정
│   └── Src/
│       ├── main.c                      # 메인 소스 (타이머/GPIO 초기화)
│       └── stm32f4xx_it.c             # 인터럽트 핸들러 구현
├── Makefile                            # 빌드 설정
└── README.md                           # 이 파일
```

## 빌드 방법

### 사전 요구사항

1. **ARM GCC 툴체인 설치**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install gcc-arm-none-eabi

   # macOS
   brew install arm-none-eabi-gcc
   ```

2. **STM32Cube HAL 라이브러리**
   - [STM32CubeF4](https://www.st.com/en/embedded-software/stm32cubef4.html) 다운로드
   - `../../STM32Cube_FW_F4/` 경로에 압축 해제
   - 또는 Makefile의 `C_INCLUDES` 경로 수정

3. **링커 스크립트 및 스타트업 파일**
   - `STM32F407VGTx_FLASH.ld` (링커 스크립트)
   - `startup_stm32f407xx.s` (스타트업 파일)
   - STM32CubeIDE나 STM32CubeMX에서 생성 가능

### 빌드 명령어

```bash
# 빌드
make

# 클린
make clean
```

## STM32CubeIDE 사용 (추천)

Makefile 대신 STM32CubeIDE를 사용하는 것을 권장합니다:

1. **STM32CubeIDE 설치**
2. **새 프로젝트 생성**
   - File → New → STM32 Project
   - STM32F407VGTx 선택
3. **소스 파일 복사**
   - `Core/Src/` 및 `Core/Inc/` 파일들을 프로젝트에 복사
4. **빌드 및 다운로드**
   - Project → Build Project
   - Run → Debug 또는 Run

## 플래시 다운로드

### ST-Link 사용

```bash
# OpenOCD 사용
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
  -c "program build/stm32f407_led_timer.elf verify reset exit"

# ST-Link 유틸리티 사용
st-flash write build/stm32f407_led_timer.bin 0x8000000
```

## 코드 수정 가이드

### LED 토글 주기 변경

`main.h` 파일에서 `TIMER_PERIOD` 수정:

```c
// 예: 100ms로 변경
#define TIMER_PERIOD  (100000-1)  // 100ms at 1MHz

// 예: 500ms로 변경
#define TIMER_PERIOD  (500000-1)  // 500ms at 1MHz

// 예: 1초로 변경
#define TIMER_PERIOD  (1000000-1) // 1000ms at 1MHz
```

### 다른 LED 핀 사용

`main.h` 파일에서 LED 핀 설정 수정:

```c
// 예: PD13 (주황색 LED) 사용
#define LED_PIN                     GPIO_PIN_13
#define LED_GPIO_PORT               GPIOD

// 예: PD14 (빨간색 LED) 사용
#define LED_PIN                     GPIO_PIN_14
#define LED_GPIO_PORT               GPIOD
```

### 다른 타이머 사용

TIM3, TIM4 등 다른 타이머를 사용하려면:

1. `main.c`에서 `TIM2` → `TIM3` 등으로 변경
2. `stm32f4xx_it.c`에서 `TIM2_IRQHandler` → `TIM3_IRQHandler` 변경
3. 클럭 활성화 및 IRQ 설정 수정

## 인터럽트 우선순위

현재 설정:
- TIM2 인터럽트 우선순위: 0 (최고 우선순위)

다른 인터럽트와 함께 사용할 경우 `MX_TIM2_Init()` 함수에서 우선순위 조정:

```c
HAL_NVIC_SetPriority(TIM2_IRQn, 2, 0);  // Preemption=2, Sub=0
```

## 디버깅 팁

1. **LED가 토글되지 않는 경우**
   - 클럭 설정 확인 (HSE 크리스탈 존재 여부)
   - GPIO 클럭 활성화 확인
   - 타이머 시작 확인 (`HAL_TIM_Base_Start_IT()`)

2. **토글 주기가 정확하지 않은 경우**
   - 시스템 클럭 주파수 확인
   - Prescaler 및 Period 값 재계산
   - 오실로스코프로 실제 주기 측정

3. **에러 핸들러로 진입하는 경우**
   - `Error_Handler()` 함수에 브레이크포인트 설정
   - HAL 초기화 반환값 확인

## 라이선스

이 프로젝트는 교육 목적으로 제공됩니다.

## 참고 자료

- [STM32F407 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00031020.pdf)
- [STM32F407 Datasheet](https://www.st.com/resource/en/datasheet/stm32f407vg.pdf)
- [STM32 HAL Documentation](https://www.st.com/resource/en/user_manual/dm00105879.pdf)
