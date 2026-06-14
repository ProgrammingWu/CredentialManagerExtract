# 说明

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

因为这个是宽字符储存的，所以窄字符打印会只打印第一个字母。宽字符打印就打印出完整密码了。