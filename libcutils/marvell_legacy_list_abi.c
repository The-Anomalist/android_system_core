/*
 * Compatibility exports for legacy Marvell/Samsung proprietary HALs.
 *
 * Android 7.1 provides these list operations as static inline functions.
 * Older ARM32 vendor binaries require externally exported C symbols.
 *
 * Keep this separate from cutils/list.h because that header already
 * defines static inline functions with the same names.
 */

struct listnode {
    struct listnode *next;
    struct listnode *prev;
};

__attribute__((visibility("default")))
void list_init(struct listnode *node)
{
    node->next = node;
    node->prev = node;
}

__attribute__((visibility("default")))
void list_add_tail(struct listnode *head, struct listnode *item)
{
    item->next = head;
    item->prev = head->prev;
    head->prev->next = item;
    head->prev = item;
}

__attribute__((visibility("default")))
void list_remove(struct listnode *item)
{
    item->next->prev = item->prev;
    item->prev->next = item->next;
}
