#include <crucible/gui/app_data.hpp>

#include <crucible/core/typing/user_registries.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <filesystem>
#include <fstream>

namespace crucible::gui
{

static const std::filesystem::path kDataPath = "data/";
static const std::filesystem::path kEnumFile = kDataPath / "enums.ser";

void AppData::load()
{
    std::ifstream file(kEnumFile);
    if (file.is_open())
        core::typing::gEnumRegistry.write()().deserialize(file);
}

void AppData::save()
{
    std::filesystem::create_directories(kDataPath);

    std::ofstream file(kEnumFile);
    if (file.is_open())
        core::typing::gEnumRegistry.read()().serialize(file);
    else
        LOG.debug(kApp) << "Cannot open \"" << kEnumFile << "\" for writing";
}

} // crucible::gui
