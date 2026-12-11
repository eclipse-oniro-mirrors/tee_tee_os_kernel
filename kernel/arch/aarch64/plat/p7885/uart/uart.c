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
#include <common/bitops.h>
#include <common/types.h>
#include <arch/mmu.h>
#include <arch/tools.h>

/* the offset of serial registers and BITs for them */
/* data registers */
#define SPRD_TXD		0x0000
#define SPRD_RXD		0x0004

/* data number in TX and RX fifo */
#define SPRD_STS1		0x000C
#define SPRD_RX_FIFO_CNT_MASK	GENMASK_ULL(7, 0)
#define SPRD_TX_FIFO_CNT_MASK	GENMASK_ULL(15, 8)

static inline unsigned int serial_in(vaddr_t base, unsigned int offset)
{
	return get32(base + offset);
}

static inline void serial_out(vaddr_t base, unsigned int offset,
			      int value)
{
	put32(base + offset, value);
}

static int sprd_poll_get_char(vaddr_t base)
{
    u32 state;
    do {
        state = serial_in(base, SPRD_STS1);
    } while (!(state & SPRD_RX_FIFO_CNT_MASK));

	return serial_in(base, SPRD_RXD);
}

static void sprd_poll_put_char(vaddr_t base, int ch)
{
    u32 state;
    do {
        state = serial_in(base, SPRD_STS1);
    } while (state & SPRD_TX_FIFO_CNT_MASK);

	serial_out(base, SPRD_TXD, ch);
}

void uart_init(void)
{
    /* Do nothing */
}

void uart_send(int c)
{
    vaddr_t base = phys_to_virt(get_uart_base());

    sprd_poll_put_char(base, c);
}

u32 uart_recv(void)
{
    return 0;
}

u32 nb_uart_recv(void)
{
    return 0;
}
