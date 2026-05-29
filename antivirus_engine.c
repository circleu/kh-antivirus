#include "antivirus_engine.h"
#include <string.h>

// 1파트가 엔진 만들기 전까지 쓸 가짜 함수
ScanResult scan_file_hash(const char* filepath) {
    ScanResult result;
    // 파일명에 "virus"가 들어가면 악성코드로 진단하는 가짜 로직
    if (strstr(filepath, "virus") != NULL) {
        result.is_malware = 1;
        strcpy(result.malware_name, "Dummy.Malware.Hash");
        result.confidence = 100.0;
    } else {
        result.is_malware = 0;
        result.confidence = 0.0;
    }
    return result;
}

// 2파트가 엔진 만들기 전까지 쓸 가짜 함수
ScanResult scan_file_similarity(const char* filepath) {
    ScanResult result;
    result.is_malware = 0;       // 무조건 정상인 척 반환
    result.confidence = 15.4;    // 가짜 코사인 유사도 점수
    return result;
}