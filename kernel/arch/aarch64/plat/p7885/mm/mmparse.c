/*
 * Copyright (c) 2023 Institute of Parallel And Distributed Systems (IPADS), Shanghai Jiao Tong University (SJTU)
 * Licensed under the Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan PSL v2.
 * You may obtain a copy of Mulan PSL v2 at:
 *     http://license.coscl.org.cn/MulanPSL2
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FIT FOR A PARTICULAR
 * PURPOSE.
 * See the Mulan PSL v2 for more details.
 */
#include <machine.h>
#include <mm/mm.h>
#include <common/macro.h>
#include <common/types.h>
#include <arch/tools.h>

static int secure_ddr_region(int rgn, paddr_t st, paddr_t ed)
{
    // TODO: secure memory for P7885
    return 0;
}

void parse_mem_map(void *info)
{
    extern char img_end;

    secure_ddr_region(1, get_tzdram_start(), get_tzdram_end());

    physmem_map_num = 1;
    physmem_map[0][0] = ROUND_UP((paddr_t)&img_end, PAGE_SIZE);
    physmem_map[0][1] = ROUND_DOWN(get_tzdram_end(), PAGE_SIZE);
    kinfo("[ChCore] physmem_map: [0x%lx, 0x%lx)\n",
          physmem_map[0][0],
          physmem_map[0][1]);

}
