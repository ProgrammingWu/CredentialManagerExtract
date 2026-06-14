# 说明

可以使用如下CMD命令，列出凭据管理器的管理的所有凭据。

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

因为这个是宽字符储存的，所以窄字符打印会只打印第一个字母。宽字符打印就打印出完整密码了。

# 适用
目前仅支持LegacyGeneric:target分类的，也就是windows凭据->普通凭据。我见过的软件，如果用凭据管理器的话，几乎都会存到普通凭据上。

而windows凭据->普通凭据。至少26年05月最新的win11系统，是无法像Web凭据一样显示密码的。
这样像虚拟机储存到 windows凭据->普通凭据 的TPM密钥，就拿不出来了。这样就意味着当前的系统无法拷贝到其他电脑上使用。

所以，这个简易程序，可以用来提取  windows凭据->普通凭据 的密码。
