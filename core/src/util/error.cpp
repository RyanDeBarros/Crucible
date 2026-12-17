#include <crucible/core/util/error.hpp>

namespace crucible::core
{

ErrorBuilder::operator Error() const
{
    return Error(stream_.str());
}

} // crucible::core
