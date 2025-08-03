# 设置中文编码
$OutputEncoding = [console]::InputEncoding = [console]::OutputEncoding = New-Object System.Text.UTF8Encoding

# 清理旧的build目录
if (Test-Path -Path "build") {
    Remove-Item -Path "build" -Recurse -Force
}

# 创建新的build目录并进入
New-Item -ItemType Directory -Path "build" | Out-Null
Set-Location -Path "build"

# 运行CMake生成项目
Write-Host "正在生成项目..."
cmake -DCMAKE_CXX_FLAGS='/utf-8' ..
if ($LASTEXITCODE -ne 0) {
    Write-Host "生成项目失败！"
    Pause
    exit 1
}

# 编译项目
Write-Host "正在编译项目..."
cmake --build . --config Release
if ($LASTEXITCODE -ne 0) {
    Write-Host "编译项目失败！"
    Pause
    exit 1
}

# 复制OpenAL32.dll到可执行文件目录
Write-Host "正在复制OpenAL32.dll..."
$openalPath = "..\dependencies\SFML-2.6.1\bin\openal32.dll"
$targetPath = ".\bin\Release\"
if (Test-Path -Path $openalPath) {
    Copy-Item -Path $openalPath -Destination $targetPath -Force
    if ($LASTEXITCODE -ne 0) {
        Write-Host "复制OpenAL32.dll失败！"
        Pause
        exit 1
    }
} else {
    Write-Host "未找到OpenAL32.dll！"
    Pause
    exit 1
}

# 完成并提示用户
Write-Host "编译和配置成功完成！"
Write-Host "可执行文件位于 build\bin\Release\plane_war.exe"

# 询问用户是否运行游戏
$run_game = Read-Host -Prompt "是否立即运行游戏？(Y/N)"
while ($true) {
    if ($run_game.ToUpper() -eq "Y") {
        Start-Process -FilePath ".\bin\Release\plane_war.exe"
        break
    } elseif ($run_game.ToUpper() -eq "N") {
        Write-Host "游戏未运行。"
        break
    } else {
        Write-Host "请输入Y或N。"
        $run_game = Read-Host -Prompt "是否立即运行游戏？(Y/N)"
    }
}

# 返回上级目录
Set-Location -Path ".."
Pause