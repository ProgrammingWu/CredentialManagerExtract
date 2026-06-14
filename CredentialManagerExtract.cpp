/**
用法可见README.md
*/

#include <iostream>

#include <windows.h>
#include <wincred.h>
#include <stdio.h>
#include <fcntl.h>   
#include <io.h>      
#pragma comment(lib, "advapi32.lib") // 链接凭据API库

int main(int argc, char* argv[])
{
    if (argc < 2) {
        printf("用法: CredExtract.exe <凭据Target名称>\n");
        return 1;
    }

    PCREDENTIALA pCred = nullptr;
    auto TargetName = argv[1];
    if (!CredReadA(TargetName, CRED_TYPE_GENERIC, 0, &pCred)) {
        printf("读取:%s失败! 错误码: %lu\n", TargetName, GetLastError());
        return 1;
    }
    printf("因为密码明文可能是宽字符，也可能是窄字符。我索性就不进行检查了。按窄字符打印一遍，按宽字符打印一遍。哪个不是乱码用哪个\n");

    {
        char* password = new char[pCred->CredentialBlobSize + 1];
        memcpy(password, pCred->CredentialBlob, pCred->CredentialBlobSize);
        password[pCred->CredentialBlobSize] = '\0';
        printf("提取%s成功!", TargetName);
        printf("密码明文（窄字符）: %s\n", password);
        delete[] password;
    }
    {
        int charCount = pCred->CredentialBlobSize / sizeof(wchar_t);
        wchar_t* password = new wchar_t[charCount + 1];
        memcpy(password, pCred->CredentialBlob, pCred->CredentialBlobSize);
        password[charCount] = L'\0';

        printf("提取%s成功!", TargetName);
        _setmode(_fileno(stdout), _O_U16TEXT);
        wprintf(L"密码明文（宽字符）: %ls\n", password);
        delete[] password;
    }
 
    CredFree(pCred);
    return 0;
}

