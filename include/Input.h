#ifndef INPUT_H
#define INPUT_H

#include <iosfwd>
#include <optional>
#include <string>

namespace Input {
std::string trim(const std::string& text);
bool validName(const std::string& name);
bool validGpa(double gpa);
bool parseInteger(const std::string& text, int minimum, int maximum, int& result);
bool parseGpa(const std::string& text, double& result);
std::optional<int> readInteger(std::istream& in, std::ostream& out,
                              const std::string& prompt, int minimum, int maximum);
std::optional<std::string> readName(std::istream& in, std::ostream& out);
std::optional<double> readGpa(std::istream& in, std::ostream& out);
}

#endif
