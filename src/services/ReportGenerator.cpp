#include "services/ReportGenerator.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>

void ReportGenerator::save(
    const std::string &fileName,
    const std::vector<ReportRow> &rows) const
{
    std::ofstream file(
        std::filesystem::u8path(fileName),
        std::ios::binary
    );

    if (!file.is_open())
    {
        throw std::runtime_error("Cannot open file");
    }

    write(file, rows);

    file.close();

    if (!file)
    {
        throw std::runtime_error("Cannot save file");
    }
}