/**
用法：因为凭据管理器不同分类下的前缀不一样。所以需要精确匹配的话，可以使用如下CMD命令，列出凭据管理器的 目标 名称。
cmdkey /list 
输出的一个结果如下：
    目标: LegacyGeneric:target=ceshi2
    类型: 普通
    用户: ceshi2yonghu
针对提取这个密码，可以使用ceshi2作为参数。也可以使用LegacyGeneric:target=ceshi2作为参数来提取。
比如输入以下命令：
CredentialManagerExtract.exe ceshi2

结果如下：
CredentialManagerExtract.exe ceshi2
因为密码明文可能是宽字符，也可能是窄字符。我索性就不进行检查了。按窄字符打印一遍，按宽字符打印一遍。哪个不是乱码用哪个
提取ceshi2成功!密码明文（窄字符）: n
提取ceshi2成功!密码明文（宽字符）: nihao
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

