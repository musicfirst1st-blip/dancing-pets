# STM32F407 프로젝트 셋업 가이드

## 필요한 추가 파일

이 프로젝트를 빌드하려면 다음 파일들이 추가로 필요합니다:

### 1. 스타트업 파일 (startup_stm32f407xx.s)

스타트업 파일은 MCU의 리셋 핸들러와 인터럽트 벡터 테이블을 정의합니다.

**획득 방법:**
- STM32CubeIDE에서 새 프로젝트 생성 시 자동 생성됨
- STM32CubeMX에서 코드 생성 시 포함됨
- [STM32CubeF4](https://github.com/STMicroelectronics/STM32CubeF4) 저장소에서 다운로드:
  ```
  Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/gcc/startup_stm32f407xx.s
  ```

**파일 위치:**
```
stm32-firmware/startup_stm32f407xx.s
```

### 2. STM32 HAL 라이브러리

HAL (Hardware Abstraction Layer) 라이브러리가 필요합니다.

**획득 방법:**
- [STM32CubeF4 다운로드](https://www.st.com/en/embedded-software/stm32cubef4.html)
- 또는 GitHub에서 클론:
  ```bash
  git clone https://github.com/STMicroelectronics/STM32CubeF4.git
  ```

**필요한 디렉토리:**
```
STM32CubeF4/
├── Drivers/
│   ├── STM32F4xx_HAL_Driver/
│   │   ├── Inc/
│   │   └── Src/
│   └── CMSIS/
│       ├── Device/ST/STM32F4xx/Include/
│       └── Include/
```

**Makefile 경로 수정:**

Makefile의 `C_INCLUDES` 섹션에서 STM32CubeF4 경로를 실제 설치 위치로 수정:

```makefile
C_INCLUDES =  \
-ICore/Inc \
-I/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Inc \
-I/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy \
-I/path/to/STM32CubeF4/Drivers/CMSIS/Device/ST/STM32F4xx/Include \
-I/path/to/STM32CubeF4/Drivers/CMSIS/Include
```

### 3. HAL 소스 파일 추가

Makefile의 `C_SOURCES`에 필요한 HAL 소스 파일 추가:

```makefile
C_SOURCES =  \
Core/Src/main.c \
Core/Src/stm32f4xx_it.c \
/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal.c \
/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_cortex.c \
/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc.c \
/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_gpio.c \
/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_tim.c \
/path/to/STM32CubeF4/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_tim_ex.c \
/path/to/STM32CubeF4/Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/system_stm32f4xx.c
```

## 추천 방법: STM32CubeIDE 사용

### STM32CubeIDE로 프로젝트 임포트

가장 간단한 방법은 STM32CubeIDE를 사용하는 것입니다:

1. **STM32CubeIDE 설치**
   - [STM32CubeIDE 다운로드](https://www.st.com/en/development-tools/stm32cubeide.html)

2. **새 STM32 프로젝트 생성**
   - File → New → STM32 Project
   - Target: STM32F407VGTx 선택
   - 프로젝트 이름 입력

3. **소스 코드 복사**
   - 생성된 프로젝트의 `Core/Src/`, `Core/Inc/` 디렉토리 내용을
   - 이 저장소의 파일들로 교체

4. **빌드 및 실행**
   - Project → Build Project
   - Run → Debug 또는 Run

### STM32CubeMX로 초기화 코드 생성

STM32CubeMX를 사용하여 필요한 모든 파일을 자동 생성할 수 있습니다:

1. **STM32CubeMX 실행**
   - [STM32CubeMX 다운로드](https://www.st.com/en/development-tools/stm32cubemx.html)

2. **새 프로젝트 생성**
   - MCU/MPU Selector → STM32F407VGTx 선택

3. **주변장치 설정**
   - Pinout & Configuration:
     - GPIO: PD12를 GPIO_Output으로 설정
     - TIM2: Activated, Prescaler=83, Counter Period=199999
   - Clock Configuration:
     - HSE 8MHz, SYSCLK 168MHz 설정
   - Project Manager:
     - Toolchain/IDE: Makefile 또는 STM32CubeIDE 선택

4. **코드 생성**
   - Generate Code
   - 생성된 코드에 이 저장소의 로직 추가

## 빌드 테스트

### 명령줄 빌드 (Makefile)

```bash
cd stm32-firmware
make clean
make
```

성공 시 `build/` 디렉토리에 다음 파일 생성:
- `stm32f407_led_timer.elf`
- `stm32f407_led_timer.hex`
- `stm32f407_led_timer.bin`

### IDE 빌드 (STM32CubeIDE)

1. Project Explorer에서 프로젝트 우클릭
2. Build Project 선택
3. 콘솔에서 빌드 결과 확인

## 플래시 프로그래밍

### STM32CubeIDE

- Run → Debug (F11) 또는 Run (Ctrl+F11)

### ST-Link Utility

```bash
st-flash write build/stm32f407_led_timer.bin 0x8000000
```

### OpenOCD

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
  -c "program build/stm32f407_led_timer.elf verify reset exit"
```

## 문제 해결

### 컴파일 에러: "stm32f4xx_hal.h: No such file or directory"

→ STM32 HAL 라이브러리 경로가 올바르지 않습니다. Makefile의 `C_INCLUDES` 확인

### 링크 에러: "undefined reference to HAL functions"

→ HAL 소스 파일이 Makefile의 `C_SOURCES`에 추가되지 않았습니다

### 플래시 다운로드 실패

→ ST-Link 드라이버 설치 확인
→ USB 연결 확인
→ 보드 전원 확인

## 추가 리소스

- [STM32F4 HAL 사용자 매뉴얼](https://www.st.com/resource/en/user_manual/dm00105879.pdf)
- [STM32CubeIDE 시작 가이드](https://www.st.com/resource/en/user_manual/dm00629856.pdf)
- [STM32F407 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00031020.pdf)
