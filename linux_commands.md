# Linux常用命令指南

本指南为Linux初学者提供常用命令的简要说明和使用示例，帮助您快速上手Linux系统。

## 1. 文件和目录操作

### ls - 列出目录内容
显示当前目录或指定目录中的文件和文件夹。

**示例：**
```bash
ls              # 列出当前目录内容
ls -l           # 以详细格式列出内容
ls -a           # 显示隐藏文件
ls /home        # 列出/home目录内容
```

### cd - 切换目录
更改当前工作目录。

**示例：**
```bash
cd /home        # 切换到/home目录
cd ~            # 切换到用户主目录
cd ..           # 切换到上级目录
cd -            # 切换到上次访问的目录
```

### pwd - 显示当前目录路径
显示当前工作目录的完整路径。

**示例：**
```bash
pwd             # 显示当前目录路径
```

### mkdir - 创建目录
创建一个或多个新目录。

**示例：**
```bash
mkdir newdir            # 创建名为newdir的目录
mkdir -p a/b/c          # 递归创建多层目录
```

### rmdir - 删除空目录
删除一个或多个空目录。

**示例：**
```bash
rmdir emptydir          # 删除空目录
```

### rm - 删除文件或目录
删除文件或目录。

**示例：**
```bash
rm file.txt             # 删除文件
rm -r dir/              # 递归删除目录及其内容
rm -f file.txt          # 强制删除文件
```

### cp - 复制文件或目录
复制文件或目录到指定位置。

**示例：**
```bash
cp file1.txt file2.txt      # 复制文件
cp -r dir1/ dir2/           # 递归复制目录
```

### mv - 移动或重命名文件/目录
移动文件或目录，或对其进行重命名。

**示例：**
```bash
mv old.txt new.txt          # 重命名文件
mv file.txt /home/user/     # 移动文件到指定目录
```

## 2. 文件查看和编辑

### cat - 查看文件内容
显示文件内容，也可用于合并文件。

**示例：**
```bash
cat file.txt            # 显示文件内容
cat file1.txt file2.txt > combined.txt  # 合并文件
```

### less - 分页查看文件
分页查看文件内容，支持滚动。

**示例：**
```bash
less file.txt           # 分页查看文件
# 使用箭头键滚动，q键退出
```

### head - 查看文件开头
显示文件的前几行内容。

**示例：**
```bash
head file.txt           # 显示文件前10行
head -n 20 file.txt     # 显示文件前20行
```

### tail - 查看文件末尾
显示文件的最后几行内容。

**示例：**
```bash
tail file.txt           # 显示文件最后10行
tail -n 20 file.txt     # 显示文件最后20行
tail -f log.txt         # 实时查看文件新增内容
```

### nano - 简单文本编辑器
简单的命令行文本编辑器。

**示例：**
```bash
nano file.txt           # 编辑文件
# Ctrl+O保存，Ctrl+X退出
```

## 3. 系统信息和进程管理

### ps - 查看进程
显示当前运行的进程。

**示例：**
```bash
ps              # 显示当前终端的进程
ps aux          # 显示所有进程详细信息
```

### top - 实时查看系统进程
实时显示系统中运行的进程和资源使用情况。

**示例：**
```bash
top             # 实时查看进程和系统资源
# q键退出
```

### kill - 终止进程
终止指定的进程。

**示例：**
```bash
kill 1234       # 终止PID为1234的进程
kill -9 1234    # 强制终止PID为1234的进程
```

### df - 查看磁盘空间
显示文件系统磁盘空间使用情况。

**示例：**
```bash
df              # 显示所有挂载点的磁盘使用情况
df -h           # 以人类可读格式显示
```

### free - 查看内存使用情况
显示系统内存使用情况。

**示例：**
```bash
free            # 显示内存使用情况
free -h         # 以人类可读格式显示
```

### uname - 查看系统信息
显示系统相关信息。

**示例：**
```bash
uname           # 显示内核名称
uname -a        # 显示所有系统信息
```

## 4. 文件搜索和文本处理

### find - 搜索文件
在目录层次结构中搜索文件。

**示例：**
```bash
find /home -name "*.txt"    # 在/home目录中搜索.txt文件
find . -type d              # 在当前目录中搜索所有目录
```

### grep - 搜索文本
在文件中搜索指定的文本模式。

**示例：**
```bash
grep "text" file.txt        # 在文件中搜索"text"
grep -r "text" /home/       # 递归搜索目录中的文本
```

### which - 查找命令位置
查找可执行命令的位置。

**示例：**
```bash
which ls            # 显示ls命令的位置
```

### history - 查看命令历史
显示之前执行过的命令历史。

**示例：**
```bash
history             # 显示命令历史
history 10          # 显示最近10条命令
```

## 5. 网络和权限管理

### ping - 测试网络连接
测试与指定主机的网络连接。

**示例：**
```bash
ping google.com     # 测试与google.com的连接
```

### chmod - 更改文件权限
更改文件或目录的访问权限。

**示例：**
```bash
chmod 755 file.sh       # 设置文件权限为rwxr-xr-x
chmod +x file.sh        # 给文件添加执行权限
```

### chown - 更改文件所有者
更改文件或目录的所有者。

**示例：**
```bash
chown user:group file.txt   # 更改文件所有者和组
```

## 结语

这些是Linux系统中最常用的命令，掌握它们将帮助您更好地使用Linux系统。随着经验的积累，您可以学习更多高级命令和技巧。建议您在实际使用中多加练习这些命令。

遇到问题时，可以使用`man command_name`查看命令的手册页获取详细帮助，例如：`man ls`。