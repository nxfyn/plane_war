#pragma once
#include <string>
#include <filesystem>

class PathUtils {
public:
    // 将路径转换为当前平台的标准格式
    static std::string normalizePath(const std::string& path) {
        #ifdef _WIN32
        std::string result = path;
        for (char& c : result) {
            if (c == '/') c = '\\';
        }
        return result;
        #else
        return path;
        #endif
    }

    // 拼接路径，自动处理路径分隔符
    static std::string joinPaths(const std::string& basePath, const std::string& relativePath) {
        #ifdef _WIN32
        return basePath + '\\' + relativePath;
        #else
        return basePath + '/' + relativePath;
        #endif
    }

    // 获取字体文件路径（根据平台）
    static std::string getFontPath(const std::string& fontName) {
        #ifdef _WIN32
        // Windows系统字体路径
        std::string windowsFontDir = "C:\\Windows\\Fonts\\";
        if (fontName == "NotoSansCJK") {
            return windowsFontDir + "NotoSansCJK-Medium.ttc"; // 用户需要安装此字体
        } else if (fontName == "SimHei") {
            return windowsFontDir + "simhei.ttf"; // Windows自带黑体
        } else if (fontName == "MicrosoftYaHei") {
            return windowsFontDir + "msyh.ttc"; // Windows自带雅黑 (使用ttc格式)
        } else if (fontName == "Arial") {
            return windowsFontDir + "arial.ttf"; // 默认Arial
        } else {
            return windowsFontDir + "arial.ttf"; // 默认Arial
        }
        #else
        // Linux系统字体路径
        if (fontName == "NotoSansCJK") {
            return "/usr/share/fonts/opentype/noto/NotoSansCJK-Medium.ttc";
        } else if (fontName == "DroidSansFallback") {
            return "/usr/share/fonts/truetype/droid/DroidSansFallbackFull.ttf";
        } else if (fontName == "DejaVuSans") {
            return "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
        } else if (fontName == "Ubuntu") {
            return "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf";
        } else if (fontName == "NimbusSans") {
            return "/usr/share/fonts/opentype/urw-base35/NimbusSans-Regular.otf";
        } else if (fontName == "uming") {
            return "/usr/share/fonts/truetype/arphic/uming.ttc";
        } else {
            return "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf";
        }
        #endif
    }
};