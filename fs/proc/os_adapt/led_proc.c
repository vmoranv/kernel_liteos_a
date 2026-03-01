/*
 * Copyright (c) 2021-2021 Huawei Device Co., Ltd. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of
 *    conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list
 *    of conditions and the following disclaimer in the documentation and/or other materials
 *    provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors may be used
 *    to endorse or promote products derived from this software without specific prior written
 *    permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "internal.h"
#include "proc_fs.h"

#include <errno.h>
#include <string.h>

#ifdef LOSCFG_DEBUG_VERSION

extern int GpioSetDir(unsigned short gpio, unsigned short dir);
extern int GpioWrite(unsigned short gpio, unsigned short val);

static int LedControl(struct ProcFile *pf, const char *buffer, size_t buflen, loff_t *ppos)
{
    int value;
    int gpio;
    char ledNum;

    (void)pf;
    (void)ppos;

    if (buffer == NULL) {
        return -EINVAL;
    }

    if (strncmp(buffer, "on ", 3) == 0) {
        value = 1;
        if (buflen != sizeof("on 1")) {
            return -EINVAL;
        }
        ledNum = buffer[3];
    } else if (strncmp(buffer, "off ", 4) == 0) {
        value = 0;
        if (buflen != sizeof("off 1")) {
            return -EINVAL;
        }
        ledNum = buffer[4];
    } else {
        return -EINVAL;
    }

    if (ledNum == '1') {
        gpio = 19;
    } else if (ledNum == '2') {
        gpio = 28;
    } else if (ledNum == '3') {
        gpio = 41;
    } else {
        return -EINVAL;
    }

    (void)GpioSetDir((unsigned short)gpio, 1);
    (void)GpioWrite((unsigned short)gpio, (unsigned short)value);
    PRINTK("gpio %d, value %d\n", gpio, value);
    return (int)buflen;
}

static const struct ProcFileOperations LED_PROC_FOPS = {
    .write = LedControl,
};

void ProcFsLedInit(void)
{
    struct ProcDirEntry *pde = CreateProcEntry("led", 0, NULL);
    if (pde == NULL) {
        PRINT_ERR("create /proc/led error.\n");
        return;
    }

    pde->procFileOps = &LED_PROC_FOPS;
}
#else
void ProcFsLedInit(void)
{
    /* do nothing in release version */
}
#endif
