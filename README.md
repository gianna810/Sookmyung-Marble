# 숙명 모두의마블 게임

## 1. 프로젝트 소개

C언어를 기반으로 구현한 숙명 모두의마블 보드게임이다.
플레이어는 주사위를 굴려 이동하고 에너지를 관리하며
강의를 수강한다. 30학점 이상을 취득하고 집에 도달하면
졸업하며 게임이 종료된다.

## 2. 주요 기능

- 다중 플레이어 설정
- 랜덤 주사위 굴리기 및 보드 이동
- 강의 수강 및 랜덤 성적 부여
- 에너지 소모 및 충전
- 실험실 및 실험 미션
- 음식카드 및 축제카드
- 졸업 조건 판단 및 성적표 출력
- 연결 리스트 및 데이터 캡슐화
- 설정 파일 입출력

## 3. 실행 방법

PowerShell에서 다음 명령어를 실행한다.

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
gcc main.c smm_object.c smm_database.c -o marble.exe
.\marble.exe
```

## 4. 게임 조작 방법

| 입력 | 기능 |
|---|---|
| Enter | 주사위 굴리기 |
| y | 강의 수강 |
| n | 강의 드랍 |
| g | 현재 성적표 확인 |
| q | 게임 종료 |

## 5. 파일 구성

- main.c : 게임 진행 및 플레이어 관리
- smm_object.c : 게임 객체 구현
- smm_object.h : 객체 관련 함수 선언
- smm_database.c : 연결 리스트 관리
- smm_database.h : 데이터베이스 함수 선언
- smm_common.h : 공통 상수 정의
- marbleBoardConfig.txt : 보드 설정
- marbleFoodConfig.txt : 음식카드 설정
- marbleFestivalConfig.txt : 축제카드 설정
- result.txt : 게임 실행 결과