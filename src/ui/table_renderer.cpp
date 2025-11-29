#include "ui/table_renderer.h"
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cstring>

TableRenderer::TableRenderer(std::shared_ptr<IConsoleAdapter> console)
    : console_(console) {}

size_t TableRenderer::CalculateDisplayWidth(const std::string& text) const {
    size_t width = 0;
    size_t i = 0;
    
    while (i < text.length()) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        
        // UTF-8 character detection
        if (c < 0x80) {
            // ASCII character (1 byte)
            width += 1;
            i += 1;
        } else if ((c & 0xE0) == 0xC0) {
            // 2-byte UTF-8 character
            width += 1;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) {
            // 3-byte UTF-8 character
            // Decode to get Unicode code point
            if (i + 2 < text.length()) {
                unsigned char c1 = static_cast<unsigned char>(text[i]);
                unsigned char c2 = static_cast<unsigned char>(text[i + 1]);
                unsigned char c3 = static_cast<unsigned char>(text[i + 2]);
                
                // Decode UTF-8 to Unicode code point
                uint32_t codepoint = ((c1 & 0x0F) << 12) | ((c2 & 0x3F) << 6) | (c3 & 0x3F);
                
                // East Asian Width determination
                // Based on Unicode East Asian Width property
                bool is_wide = 
                    // CJK Unified Ideographs
                    (codepoint >= 0x4E00 && codepoint <= 0x9FFF) ||
                    // CJK Compatibility Ideographs
                    (codepoint >= 0xF900 && codepoint <= 0xFAFF) ||
                    // CJK Unified Ideographs Extension A
                    (codepoint >= 0x3400 && codepoint <= 0x4DBF) ||
                    // Hiragana
                    (codepoint >= 0x3040 && codepoint <= 0x309F) ||
                    // Katakana
                    (codepoint >= 0x30A0 && codepoint <= 0x30FF) ||
                    // Hangul Syllables
                    (codepoint >= 0xAC00 && codepoint <= 0xD7AF) ||
                    // Fullwidth Forms
                    (codepoint >= 0xFF00 && codepoint <= 0xFFEF);
                
                width += is_wide ? 2 : 1;
            } else {
                width += 1;
            }
            i += 3;
        } else if ((c & 0xF8) == 0xF0) {
            // 4-byte UTF-8 character (emoji, etc.)
            width += 2;
            i += 4;
        } else {
            // Invalid UTF-8, skip
            i += 1;
        }
    }
    
    return width;
}

std::string TableRenderer::TruncateText(const std::string& text, size_t max_width) const {
    if (max_width < 3) {
        return "...";
    }
    
    size_t current_width = 0;
    size_t byte_pos = 0;
    
    while (byte_pos < text.length()) {
        unsigned char c = static_cast<unsigned char>(text[byte_pos]);
        size_t char_width = 0;
        size_t char_bytes = 0;
        
        if (c < 0x80) {
            char_width = 1;
            char_bytes = 1;
        } else if ((c & 0xE0) == 0xC0) {
            char_width = 1;
            char_bytes = 2;
        } else if ((c & 0xF0) == 0xE0) {
            // Decode UTF-8 to Unicode code point
            if (byte_pos + 2 < text.length()) {
                unsigned char c1 = static_cast<unsigned char>(text[byte_pos]);
                unsigned char c2 = static_cast<unsigned char>(text[byte_pos + 1]);
                unsigned char c3 = static_cast<unsigned char>(text[byte_pos + 2]);
                
                uint32_t codepoint = ((c1 & 0x0F) << 12) | ((c2 & 0x3F) << 6) | (c3 & 0x3F);
                
                // Check if wide character
                bool is_wide = 
                    (codepoint >= 0x4E00 && codepoint <= 0x9FFF) ||
                    (codepoint >= 0xF900 && codepoint <= 0xFAFF) ||
                    (codepoint >= 0x3400 && codepoint <= 0x4DBF) ||
                    (codepoint >= 0x3040 && codepoint <= 0x309F) ||
                    (codepoint >= 0x30A0 && codepoint <= 0x30FF) ||
                    (codepoint >= 0xAC00 && codepoint <= 0xD7AF) ||
                    (codepoint >= 0xFF00 && codepoint <= 0xFFEF);
                
                char_width = is_wide ? 2 : 1;
            } else {
                char_width = 1;
            }
            char_bytes = 3;
        } else if ((c & 0xF8) == 0xF0) {
            char_width = 2;
            char_bytes = 4;
        } else {
            byte_pos += 1;
            continue;
        }
        
        // Check if adding this character would exceed max_width
        if (current_width + char_width > max_width - 3) {
            // Truncate and add ellipsis
            return text.substr(0, byte_pos) + "...";
        }
        
        current_width += char_width;
        byte_pos += char_bytes;
    }
    
    // Text fits within max_width
    return text;
}

std::string TableRenderer::FormatTimestamp(std::time_t timestamp) const {
    if (timestamp == 0) {
        return "N/A";
    }
    
    std::tm* tm_info = std::localtime(&timestamp);
    std::ostringstream oss;
    oss << std::put_time(tm_info, "%Y-%m-%d %H:%M");
    return oss.str();
}

ConsoleColor TableRenderer::GetDifficultyColor(double difficulty) const {
    if (difficulty < 3.0) {
        return ConsoleColor::Green;  // Easy
    } else if (difficulty < 6.0) {
        return ConsoleColor::Yellow; // Medium
    } else {
        return ConsoleColor::Red;    // Hard
    }
}

ConsoleColor TableRenderer::GetStabilityColor(double stability) const {
    if (stability < 2.0) {
        return ConsoleColor::Red;    // Low stability
    } else if (stability < 7.0) {
        return ConsoleColor::Yellow; // Medium stability
    } else {
        return ConsoleColor::Green;  // High stability
    }
}

std::string TableRenderer::PadToWidth(const std::string& text, size_t width) const {
    size_t display_width = CalculateDisplayWidth(text);
    if (display_width >= width) {
        return text;
    }
    
    // Add spaces to reach desired width
    size_t padding = width - display_width;
    return text + std::string(padding, ' ');
}

void TableRenderer::PrintSeparator(const std::vector<size_t>& column_widths) {
    console_->Print("+", ConsoleColor::Gray);
    for (size_t width : column_widths) {
        console_->Print(std::string(width + 2, '-'), ConsoleColor::Gray);
        console_->Print("+", ConsoleColor::Gray);
    }
    console_->Print("\n");
}

void TableRenderer::PrintRow(const std::vector<std::string>& cells,
                             const std::vector<size_t>& column_widths,
                             const std::vector<ConsoleColor>& colors) {
    console_->Print("|", ConsoleColor::Gray);
    
    for (size_t i = 0; i < cells.size(); ++i) {
        console_->Print(" ");
        
        std::string padded = PadToWidth(cells[i], column_widths[i]);
        ConsoleColor color = (i < colors.size()) ? colors[i] : ConsoleColor::Reset;
        console_->Print(padded, color);
        
        console_->Print(" ");
        console_->Print("|", ConsoleColor::Gray);
    }
    console_->Print("\n");
}

void TableRenderer::RenderDueItems(const std::vector<DueItem>& items) {
    if (items.empty()) {
        console_->Print("No due items to display.\n", ConsoleColor::Yellow);
        return;
    }
    
    // Define column headers
    std::vector<std::string> headers = {
        "Path", "Due Date", "Last Review", "Difficulty", "Stability", "Reps"
    };
    
    // Define maximum column widths (to prevent overly wide tables)
    const size_t max_path_width = 40;
    const size_t date_width = 16;  // "YYYY-MM-DD HH:MM"
    const size_t difficulty_width = 10;
    const size_t stability_width = 10;
    const size_t reps_width = 6;
    
    std::vector<size_t> column_widths = {
        max_path_width, date_width, date_width, 
        difficulty_width, stability_width, reps_width
    };
    
    // Print header
    PrintSeparator(column_widths);
    PrintRow(headers, column_widths, 
             std::vector<ConsoleColor>(headers.size(), ConsoleColor::Bold));
    PrintSeparator(column_widths);
    
    // Print each item
    for (const auto& item : items) {
        std::vector<std::string> cells;
        std::vector<ConsoleColor> colors;
        
        // Path (truncate if too long)
        cells.push_back(TruncateText(item.relative_path, max_path_width));
        colors.push_back(ConsoleColor::Cyan);
        
        // Due date
        cells.push_back(FormatTimestamp(item.due));
        colors.push_back(ConsoleColor::Reset);
        
        // Last review
        cells.push_back(FormatTimestamp(item.last_review));
        colors.push_back(ConsoleColor::Gray);
        
        // Difficulty (with color coding)
        std::ostringstream diff_oss;
        diff_oss << std::fixed << std::setprecision(2) << item.difficulty;
        cells.push_back(diff_oss.str());
        colors.push_back(GetDifficultyColor(item.difficulty));
        
        // Stability (with color coding)
        std::ostringstream stab_oss;
        stab_oss << std::fixed << std::setprecision(2) << item.stability;
        cells.push_back(stab_oss.str());
        colors.push_back(GetStabilityColor(item.stability));
        
        // Reps
        cells.push_back(std::to_string(item.reps));
        colors.push_back(ConsoleColor::Reset);
        
        PrintRow(cells, column_widths, colors);
    }
    
    PrintSeparator(column_widths);
    
    // Print summary
    console_->Print("\nTotal items: ", ConsoleColor::Bold);
    console_->Print(std::to_string(items.size()) + "\n", ConsoleColor::Green);
}
