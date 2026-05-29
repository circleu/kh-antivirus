#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN "cls"
    #define SLEEP_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define CLEAR_SCREEN "clear"
    #define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

// 가짜 검사 프로그레스 바 연출 함수
void play_progress_bar() {
    printf("\n[검사 진행률]\n");
    for (int i = 0; i <= 100; i += 5) {
        // \r을 쓰면 줄바꿈 없이 맨 앞으로 커서가 이동해 덮어씁니다.
        printf("\r[");
        int progress = i / 5;
        for (int j = 0; j < 20; j++) {
            if (j < progress) printf("=");
            else printf(" ");
        }
        printf("] %d%%", i);
        fflush(stdout); // 터미널 출력 즉시 갱신
        SLEEP_MS(100);  // 0.1초씩 대기하며 연출
    }
    printf("\n\n검사가 완료되었습니다!\n");
}

int main() {
    int choice = 0;

    while (1) {
        system(CLEAR_SCREEN);
        printf("=========================================\n");
        printf("    🛡️  동아리 안티바이러스 시스템 v1.0    \n");
        printf("=========================================\n");
        printf(" 1. 빠른 파일 검사 (해시 기반)\n");
        printf(" 2. 지능형 정밀 검사 (명령어 유사도)\n");
        printf(" 3. 실시간 모니터링 켜기\n");
        printf(" 4. 프로그램 종료\n");
        printf("=========================================\n");
        printf(" 메뉴를 선택하세요 (1~4): ");
        
        if (scanf("%d", &choice) != 1) {
            // 숫자가 아닌 문자가 입력되었을 때 버퍼를 비워 무한루프 방지
            while (getchar() != '\n');
            continue;
        }

        if (choice == 4) {
            printf("\n백신 프로그램을 종료합니다. 안전한 하루 되세요!\n");
            break;
        }

        switch (choice) {
            case 1:
                system(CLEAR_SCREEN);
                printf("[1. 빠른 파일 검사 모드]\n");
                printf("검사할 파일 경로 입력: ");
                char hash_path[256];
                scanf("%s", hash_path);
                
                play_progress_bar();
                
                // 가짜 결과 출력 (나중에 1파트 엔진과 연동할 곳)
                printf("▶ 검사 파일: %s\n", hash_path);
                printf("▶ 결과: [안전] 발견된 위협이 없습니다.\n");
                
                printf("\n엔터를 누르면 메인 메뉴로 돌아갑니다...");
                getchar(); getchar(); 
                break;

            case 2:
                system(CLEAR_SCREEN);
                printf("[2. 지능형 정밀 검사 모드]\n");
                printf("검사할 바이너리 경로 입력: ");
                char sim_path[256];
                scanf("%s", sim_path);
                
                play_progress_bar();
                
                // 가짜 결과 출력 (나중에 2파트 엔진과 연동할 곳)
                printf("▶ 분석 파일: %s\n", sim_path);
                printf("▶ 최고 유사도 점수: 12.4%%\n");
                printf("▶ 결과: [안전] 정상적인 프로그램으로 판단됩니다.\n");
                
                printf("\n엔터를 누르면 메인 메뉴로 돌아갑니다...");
                getchar(); getchar();
                break;

            case 3:
                system(CLEAR_SCREEN);
                printf("[3. 실시간 모니터링 모드]\n");
                printf("현재 지정된 폴더를 감시 중입니다...\n");
                printf("(실시간 로그가 여기에 출력됩니다. 종료하려면 Ctrl+C)\n\n");
                
                // 가짜 로그 연출 (나중에 3파트 실시간 엔진 스레드가 채울 곳)
                printf("[INFO] 감시 엔진 시작됨.\n");
                SLEEP_MS(1500);
                printf("[INFO] New File Detected: C:\\Downloads\\test.exe\n");
                SLEEP_MS(1000);
                printf("[INFO] Scan Result: Clean\n");
                
                printf("\n엔터를 누르면 메인 메뉴로 돌아갑니다...");
                getchar(); getchar();
                break;

            default:
                printf("\n잘못된 선택입니다. 1에서 4 사이의 숫자를 입력해주세요.\n");
                SLEEP_MS(1500);
                break;
        }
    }

    return 0;
}