// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2025 Project Author(s)
//<!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
#include "../src/stdafx.h"
#include "../src/structures/linkedlist/ellist.h"
inline void log_assertion(const char *desc, bool expr) {
    printf("\033[1;3%dm[DEBUG]\033[0m %s\n", (int) expr+1, desc);
}
int main(int argc, char const *argv[]) {
    ICHI_ELLIST_PTYPE list_size = 2;
    ichi::ELList<ICHI_ELLIST_DTYPE> list(list_size);
    printf(
        "\033[1;34m[DEBUG]\033[0m List Size: %d\n",
        list.size_limit());
    log_assertion("List: Empty", list.list_empty());
    log_assertion("List: Full", list.list_full());
    //
    ICHI_ELLIST_DTYPE d1 = 139;
    ICHI_ELLIST_PTYPE h1 = list.list_append_head(d1);
    log_assertion("h1!=NULL", h1 != ICHI_ELLIST_PNULL);
    log_assertion("h1->data", list.pool_get_data(h1) == d1);
    printf(
        "\033[1;34m[DEBUG]\033[0m List Occupied: %d\n",
        list.size_current());
    //
    log_assertion("List: Empty", list.list_empty());
    log_assertion("List: Full", list.list_full());
    //
    ICHI_ELLIST_DTYPE d2 = 811;
    ICHI_ELLIST_PTYPE h2 = list.list_append_tail(d2);
    log_assertion("h2!=NULL", h2 != ICHI_ELLIST_PNULL);
    log_assertion("h2->data", list.pool_get_data(h2) == d2);
    printf(
        "\033[1;34m[DEBUG]\033[0m List Occupied: %d\n",
        list.size_current());
    //
    log_assertion("List: Empty", list.list_empty());
    log_assertion("List: Full", list.list_full());
    log_assertion("h1->next==h2", list.pool_get_next(h1) == h2);
    log_assertion("h2->prev==h1", list.pool_get_prev(h2) == h1);
    //
    printf("\033[1;36m[INFO]\033[0m  Sharing the World!\n");
    return 0;
}