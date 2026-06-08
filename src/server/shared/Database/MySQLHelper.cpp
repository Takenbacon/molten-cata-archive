#include "MySQLHelper.h"
#include "Define.h"

#ifdef _WIN32
# include <winsock2.h>
#endif
#include <mysql.h>

namespace MySQLHelper {

void startLibrary()
{
    mysql_library_init(0, NULL, NULL);
}

void stopLibrary()
{
    mysql_library_end();
}

void stopThread()
{
    mysql_thread_end();
}

bool libraryThreadSafe()
{
    return mysql_thread_safe() == 1;
}

} // namespace MySQLHelper
