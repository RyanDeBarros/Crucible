#include <crucible/gui/app_data.hpp>

#include <crucible/core/typing/enum_registry.hpp>
#include <crucible/core/typing/struct_registry.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <filesystem>
#include <fstream>

namespace crucible::gui
{

static const std::filesystem::path kDataPath = "data/";
static const std::filesystem::path kEnumsFile = kDataPath / "enums.ser";
static const std::filesystem::path kStructsFile = kDataPath / "structs.ser";

static void load_enums()
{
    std::ifstream file(kEnumsFile);
    if (file.is_open())
        core::typing::gEnumRegistry.write()().deserialize(file);
}

static void load_structs()
{
    std::ifstream file(kStructsFile);
    if (file.is_open())
        core::typing::gStructRegistry.write()().deserialize(file);
}

void AppData::load()
{
    load_enums();
    load_structs();
}

static void save_enums()
{
    std::ofstream file(kEnumsFile);
    if (file.is_open())
        core::typing::gEnumRegistry.read()().serialize(file);
    else
        LOG.debug(kApp) << "Cannot open \"" << kEnumsFile << "\" for writing";
}

static void save_structs()
{
    std::ofstream file(kStructsFile);
    if (file.is_open())
        core::typing::gStructRegistry.read()().serialize(file);
    else
        LOG.debug(kApp) << "Cannot open \"" << kStructsFile << "\" for writing";
}

void AppData::save()
{
    std::filesystem::create_directories(kDataPath);
    save_enums();
    save_structs();
}

} // crucible::gui
