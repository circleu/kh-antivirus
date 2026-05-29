#ifndef ANTIVIRUS_ENGINE_H
#define ANTIVIRUS_ENGINE_H

// 검사 결과를 담을 구조체 약속
typedef struct {
    int is_malware;          // 1: 악성코드, 0: 정상
    char malware_name[50];   // 악성코드 이름
    float confidence;        // 확신도 또는 유사도 (%)
} ScanResult;

// 1파트와 2파트가 미래에 만들 함수의 '이름'만 미리 선언
ScanResult scan_file_hash(const char* filepath);
ScanResult scan_file_similarity(const char* filepath);

#endif