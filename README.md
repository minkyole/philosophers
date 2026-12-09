<div align="center">

# 🍝 philosophers

**I never thought philosophy would be so deadly**

![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=white)
![pthread](https://img.shields.io/badge/pthread-mutex-E34F26?style=for-the-badge)
![process](https://img.shields.io/badge/process-semaphore-7952B3?style=for-the-badge)
![42 Seoul](https://img.shields.io/badge/42_Seoul-000000?style=for-the-badge&logo=42&logoColor=white)

*식사하는 철학자 문제로 배우는 동시성*

</div>

---

## 📖 소개

원탁에 앉은 철학자들이 양옆의 포크를 나눠 쓰며 **먹고 🍝, 자고 😴, 생각합니다 🤔.**
정해진 시간 안에 먹지 못하면 죽습니다 💀.
**교착 상태(deadlock)와 기아(starvation) 없이** 모두 살아남도록 동시성을 제어하는 것이 목표입니다.

## 🔁 철학자의 상태

```mermaid
%%{init: {"flowchart": {"htmlLabels": false}} }%%
stateDiagram-v2
    [*] --> Thinking
    Thinking --> TakingForks: 포크 2개 집기
    TakingForks --> Eating
    Eating --> Sleeping: 포크 내려놓기
    Sleeping --> Thinking
    Thinking --> Died: time_to_die 초과
    TakingForks --> Died: time_to_die 초과
    Died --> [*]
```

## ⚙️ 구현 방식

<table>
<tr>
<th width="50%">🧵 Mandatory · <code>philo/</code></th>
<th width="50%">🎁 Bonus · <code>philo_bonus/</code></th>
</tr>
<tr>
<td valign="top">

- 철학자 1명 = **스레드** 1개
- 포크 1개 = **뮤텍스** 1개
- 모니터가 사망과 식사 횟수를 감시
- 공유 상태(마지막 식사 시각 등)를 뮤텍스로 보호

</td>
<td valign="top">

- 철학자 1명 = **프로세스** 1개
- 포크 묶음 = **세마포어**
- 한 명이 죽으면 모든 프로세스 종료
- 출력도 세마포어로 보호해 로그가 섞이지 않게

</td>
</tr>
</table>

## 🚀 빌드 및 실행

```bash
cd philo && make
./philo <철학자 수> <time_to_die> <time_to_eat> <time_to_sleep> [식사 횟수]

cd philo_bonus && make
./philo_bonus 5 800 200 200 7
```

| 예시 | 의미 |
|---|---|
| `./philo 5 800 200 200` | 5명, 800ms 안에 못 먹으면 사망, 식사 200ms, 수면 200ms |
| `./philo 5 800 200 200 7` | 모두 7번씩 먹으면 종료 |

## 🗂️ 구조

<details>
<summary><b>파일별 역할 보기</b></summary>

| 파일 | 역할 |
|---|---|
| `philosophers_setting.c` | 인자 파싱과 초기화 |
| `philosophers.c`, `philo_thread_util*.c` | 철학자 루틴 (먹기 · 자기 · 생각하기) |
| `monitor.c` | 사망 · 종료 조건 감시 |
| `philo_process_util*_bonus.c`, `fork_bonus.c` | 보너스: 프로세스와 세마포어 |

</details>
