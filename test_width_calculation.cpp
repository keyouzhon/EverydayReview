#include <iostream>
#include <string>
#include <iomanip>

// 复制表格渲染器的宽度计算逻辑
size_t CalculateDisplayWidth(const std::string& text) {
    size_t width = 0;
    size_t i = 0;
    
    while (i < text.length()) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        
        if (c < 0x80) {
            width += 1;
            i += 1;
        } else if ((c & 0xE0) == 0xC0) {
            width += 1;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) {
            if (i + 2 < text.length()) {
                unsigned char c1 = static_cast<unsigned char>(text[i]);
                unsigned char c2 = static_cast<unsigned char>(text[i + 1]);
                unsigned char c3 = static_cast<unsigned char>(text[i + 2]);
                
                uint32_t codepoint = ((c1 & 0x0F) << 12) | ((c2 & 0x3F) << 6) | (c3 & 0x3F);
                
                bool is_wide = 
                    (codepoint >= 0x4E00 && codepoint <= 0x9FFF) ||
                    (codepoint >= 0xF900 && codepoint <= 0xFAFF) ||
                    (codepoint >= 0x3400 && codepoint <= 0x4DBF) ||
                    (codepoint >= 0x3040 && codepoint <= 0x309F) ||
                    (codepoint >= 0x30A0 && codepoint <= 0x30FF) ||
                    (codepoint >= 0xAC00 && codepoint <= 0xD7AF) ||
                    (codepoint >= 0xFF00 && codepoint <= 0xFFEF);
                
                width += is_wide ? 2 : 1;
            } else {
                width += 1;
            }
            i += 3;
        } else if ((c & 0xF8) == 0xF0) {
            width += 2;
            i += 4;
        } else {
            i += 1;
        }
    }
    
    return width;
}

int main() {
    // 测试字符串
    std::string tests[] = {
        "Hello",
        "中文",
        "test_notes\\中文测试.md",
        "BUILD.md",
        "日本語",
        "한글",
        "Mixed中英文",
        "Difficulty",
        "难度"
    };
    
    std::cout << "Character Width Calculation Test\n";
    std::cout << "=================================\n\n";
    
    for (const auto& test : tests) {
        size_t width = CalculateDisplayWidth(test);
        std::cout << std::setw(30) << std::left << test 
                  << " -> Width: " << width << "\n";
    }
    
    return 0;
}
