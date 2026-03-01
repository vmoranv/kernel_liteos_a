#include "shell.h"
#include "shcmd.h"

#include <stdlib.h>

INT32 AddCmd(UINT32 argc, const CHAR **argv)
{
    INT32 result = 0;
    char *end = NULL;

    if (argc <= 1) {
        PRINTK("add arg1 arg2 ...\n");
        return 0;
    }

    for (UINT32 i = 1; i < argc; i++) {
        result += (INT32)strtoul(argv[i], &end, 10);
    }

    PRINTK("the result is %d\n", result);
    return 0;
}

SHELLCMD_ENTRY(add_shellcmd, CMD_TYPE_EX, "add", XARGS, (CmdCallBackFunc)AddCmd);
