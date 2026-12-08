# philosophers

> 42 Seoul · 식사하는 철학자 문제 (C, pthread / semaphore)

원탁에 앉은 철학자들이 포크를 나눠 쓰며 먹고, 자고, 생각합니다.
교착 상태(deadlock)와 기아(starvation) 없이 동시성을 제어하는 것이 목표입니다.

## 구현

| 파트 | 방식 |
|---|---|
| `philo/` (Mandatory) | 철학자마다 **스레드**, 포크마다 **뮤텍스**. 모니터가 죽음과 식사 횟수를 감시 |
| `philo_bonus/` (Bonus) | 철학자마다 **프로세스**, 포크는 **세마포어**. 한 명이 죽으면 모든 프로세스 종료 |

- 출력 로그가 섞이지 않도록 출력도 뮤텍스(세마포어)로 보호
- 공유 상태(마지막 식사 시각, 식사 횟수)에 대한 경쟁 조건 방지

## 빌드 및 실행

```bash
cd philo && make
./philo <철학자 수> <time_to_die> <time_to_eat> <time_to_sleep> [각자 먹어야 할 횟수]

# 예: 철학자 5명, 800ms 안에 못 먹으면 사망, 식사 200ms, 수면 200ms
./philo 5 800 200 200

cd philo_bonus && make
./philo_bonus 5 800 200 200 7
```

## 구조

| 파일 | 역할 |
|---|---|
| `philosophers_setting.c` | 인자 파싱과 초기화 |
| `philosophers.c`, `philo_thread_util*.c` | 철학자 루틴 (먹기, 자기, 생각하기) |
| `monitor.c` | 사망·종료 조건 감시 |
| `philo_process_util*_bonus.c`, `fork_bonus.c` | 보너스: 프로세스와 세마포어 |
