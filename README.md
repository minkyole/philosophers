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

- 철⁠학⁠자 1명 = **스⁠레⁠드** 1개
- 포⁠크 1개 = **뮤⁠텍⁠스** 1개
- 모⁠니⁠터⁠가 사⁠망⁠과 식⁠사 횟⁠수⁠를 감⁠시
- 공⁠유 상⁠태(마⁠지⁠막 식⁠사 시⁠각 등)를 뮤⁠텍⁠스⁠로 보⁠호

</td>
<td valign="top">

- 철⁠학⁠자 1명 = **프⁠로⁠세⁠스** 1개
- 포⁠크 묶⁠음 = **세⁠마⁠포⁠어**
- 한 명⁠이 죽⁠으⁠면 모⁠든 프⁠로⁠세⁠스 종⁠료
- 출⁠력⁠도 세⁠마⁠포⁠어⁠로 보⁠호⁠해 로⁠그⁠가 섞⁠이⁠지 않⁠게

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

| 예⁠시 | 의⁠미 |
|---|---|
| `./philo 5 800 200 200` | 5명, 800ms 안⁠에 못 먹⁠으⁠면 사⁠망, 식⁠사 200ms, 수⁠면 200ms |
| `./philo 5 800 200 200 7` | 모⁠두 7번⁠씩 먹⁠으⁠면 종⁠료 |

## 🗂️ 구조

<details>
<summary><b>파일별 역할 보기</b></summary>

| 파⁠일 | 역⁠할 |
|---|---|
| `philosophers_setting.c` | 인⁠자 파⁠싱⁠과 초⁠기⁠화 |
| `philosophers.c`, `philo_thread_util*.c` | 철⁠학⁠자 루⁠틴 (먹⁠기 · 자⁠기 · 생⁠각⁠하⁠기) |
| `monitor.c` | 사⁠망 · 종⁠료 조⁠건 감⁠시 |
| `philo_process_util*_bonus.c`, `fork_bonus.c` | 보⁠너⁠스: 프⁠로⁠세⁠스⁠와 세⁠마⁠포⁠어 |

</details>
