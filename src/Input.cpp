#include "Input.h"

#include <charconv>
#include <cmath>
#include <cstdint>
#include <istream>
#include <locale>
#include <ostream>
#include <sstream>
#include <system_error>

namespace Input {
std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n\f\v");
    if (first == std::string::npos) return {};
    const auto last = text.find_last_not_of(" \t\r\n\f\v");
    return text.substr(first, last - first + 1);
}

bool validName(const std::string& name) {
    if (name.empty() || name != trim(name)) return false;
    // Count UTF-8 characters, not bytes; reject malformed text and controls.
    std::size_t count = 0;
    for (std::size_t i = 0; i < name.size();) {
        const auto lead = static_cast<unsigned char>(name[i]);
        std::size_t length = 0;
        std::uint32_t code = 0;
        if (lead < 0x80) { length = 1; code = lead; }
        else if (lead >= 0xC2 && lead <= 0xDF) { length = 2; code = lead & 0x1F; }
        else if (lead >= 0xE0 && lead <= 0xEF) { length = 3; code = lead & 0x0F; }
        else if (lead >= 0xF0 && lead <= 0xF4) { length = 4; code = lead & 0x07; }
        else return false;
        if (i + length > name.size()) return false;
        for (std::size_t j = 1; j < length; ++j) {
            const auto byte = static_cast<unsigned char>(name[i + j]);
            if ((byte & 0xC0) != 0x80) return false;
            code = (code << 6) | (byte & 0x3F);
        }
        if ((length == 3 && code < 0x800) || (length == 4 && code < 0x10000)
            || code > 0x10FFFF || (code >= 0xD800 && code <= 0xDFFF)
            || code < 0x20 || (code >= 0x7F && code <= 0x9F)) return false;
        if (++count > 100) return false;
        i += length;
    }
    return true;
}

bool validGpa(double gpa) {
    return std::isfinite(gpa) && gpa >= 0.0 && gpa <= 4.0;
}
bool parseInteger(const std::string& text, int minimum, int maximum, int& result) {
    const std::string value = trim(text);
    if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos)
        return false;
    int parsed = 0;
    const auto conversion = std::from_chars(value.data(), value.data() + value.size(), parsed);
    if (conversion.ec != std::errc{} || conversion.ptr != value.data() + value.size()
        || parsed < minimum || parsed > maximum) return false;
    result = parsed;
    return true;
}

bool parseGpa(const std::string& text, double& result) {
    std::istringstream parser(trim(text));
    parser.imbue(std::locale::classic());
    double parsed = 0;
    if (!(parser >> parsed)) return false;
    parser >> std::ws;
    if (!parser.eof() || !validGpa(parsed)) return false;
    result = parsed;
    return true;
}

std::optional<int> readInteger(std::istream& in, std::ostream& out,
                              const std::string& prompt, int minimum, int maximum) {
    std::string line;
    while (true) {
        out << prompt;
        if (!std::getline(in, line)) return std::nullopt;
        int value = 0;
        if (parseInteger(line, minimum, maximum, value)) return value;
        out << "Invalid integer. Enter " << minimum << " through " << maximum << ".\n";
    }
}

std::optional<std::string> readName(std::istream& in, std::ostream& out) {
    std::string line;
    while (true) {
        out << "Name (1-100 characters): ";
        if (!std::getline(in, line)) return std::nullopt;
        line = trim(line);
        if (validName(line)) return line;
        out << "Invalid name. Use 1-100 characters, with no control characters.\n";
    }
}
std::optional<double> readGpa(std::istream& in, std::ostream& out) {
    std::string line;
    while (true) {
        out << "GPA (0.00-4.00): ";
        if (!std::getline(in, line)) return std::nullopt;
        double value = 0;
        if (parseGpa(line, value)) return value;
        out << "Invalid GPA. Enter a finite number from 0.00 through 4.00.\n";
    }
}
}
