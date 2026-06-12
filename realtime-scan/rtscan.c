#include <stdio.h>
#include <windows.h>
#include <conio.h>


int scan_hash(const char* path);
int scan_cosine(const char* path);

// arg 0:           -
// arg 1:           isScanRecursive
// arg 2 - infty:   scanPath
int main(int argc, char** argv) {
    if (argc <= 1) {
        printf("too few arguments.\n");
        return 1;
    }

    HANDLE dir = CreateFile(
        argv[2],
        FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        NULL
    );
    if (dir == INVALID_HANDLE_VALUE) {
        printf("%lu: failed to open directory handle.\n", GetLastError());
        return 1;
    }

    printf("starting realtime scanning...\n");

    BYTE ret[1024] = {0, };
    DWORD retcnt = 0;
    BOOL isrec = TRUE ? argv[1][0] == 'y' | argv[1][0] == 'Y' : FALSE;
    BOOL isexit = FALSE;

    while (TRUE) {
        if (
            ReadDirectoryChangesW(
                dir,
                ret,
                sizeof(ret),
                isrec,
                FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE,
                &retcnt,
                NULL,
                NULL
            )
        ) {
            FILE_NOTIFY_INFORMATION* info = (FILE_NOTIFY_INFORMATION*)ret;
            while (info != NULL) {
                CHAR buf[PATH_MAX];
                wcstombs(buf, info->FileName, info->FileNameLength);

                CHAR path[PATH_MAX];
                strcpy(path, argv[2]);
                strcat(path, buf);

                if (info->Action == FILE_ACTION_ADDED) {
                    printf("%s: new file created.\n", path);
                }
                else if (info->Action == FILE_ACTION_MODIFIED) {
                    printf("%s: file modified.\n", path);
                }
                
                if (info->NextEntryOffset == 0) break;
                info = (FILE_NOTIFY_INFORMATION*)((BYTE*)info + info->NextEntryOffset);
            }
        }
    }

    CloseHandle(dir);
    return 0;
}