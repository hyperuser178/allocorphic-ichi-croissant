// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2025 Project Author(s)
//<!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
#if !defined(ICHI_ELLIST_H__1243B485_F125_45CE_A34B_344377E8460C__INCLUDED_)
#define      ICHI_ELLIST_H__1243B485_F125_45CE_A34B_344377E8460C__INCLUDED_
#include "../../stdafx.h"
namespace ichi {
/**
 * @brief Class of a Nodes' Pool
 *  with a Stack-styled Freelist
 */
template <typename dtype=ICHI_ELLIST_DTYPE>
class EL_Nodespool {
public:
    /**
     * @brief Structure of a Node
     *  in an Array-emulated Nodespool
     */
    typedef struct EL_Node {
        dtype data;
        bool occupied;
        ICHI_ELLIST_PTYPE prev;
        ICHI_ELLIST_PTYPE next;
    } node;
private:
    /* data */
    node * pool;
    ICHI_ELLIST_PTYPE k_newest, // Index of the Newest Node
                      n_limit,  // Capacity of the Pool
                      fsl_t,    // It's Top
                     *fsl;      //  & Stack-styled Freelist
public:
    /**
     * @brief Checking if the "pointer" of specified Node is valid
     */
    bool eptr_invalid(ICHI_ELLIST_PTYPE h) const {
        return h < 0 || h >= n_limit;
    }
    // General Constructor(s) of Nodespool
    void init_nodespool(ICHI_ELLIST_PTYPE);
    /**
     * @brief Generally Initializing a Nodes' Pool,
     *  & Allocating Memory for a Pool & its Stack-styled Freelist,
     *  with Setting its Length to a Default Value
     */
    inline void init_nodespool() {
        return init_nodespool(ICHI_ELLIST_LENGTH_DEFAULT);
    }
    /**
     * @brief Default constructor for EL_Nodespool class
     * @pre None
     * @post Creates an empty nodespool with no allocated memory
     * @note All member pointers are initialized to nullptr/0 to ensure safe initialization
     */
    EL_Nodespool()
        : pool (nullptr),
          k_newest (0),
          n_limit (ICHI_ELLIST_PNULL),
          fsl_t (0),
          fsl (nullptr) {}
    /**
     * @brief Destructor for EL_Nodespool class
     * @pre The nodespool has been properly initialized
     * @post All allocated memory is freed, no memory leaks
     * @warning All nodes and their data will be destroyed
     */
    ~EL_Nodespool();
    // Allocation & Free
    ICHI_ELLIST_PTYPE node_alloc();
    void node_free(ICHI_ELLIST_PTYPE);
    // I/O of Node Members
    /**
     * @brief Retrieves the data stored in a specified node
     * @param h The index of the node to get data from
     * @return The data stored in the node, or a default-constructed dtype if h is invalid
     * @pre The index h should be valid and refer to an allocated node
     * @post The node's data remains unchanged
     * @warning Returns default-constructed dtype if h is invalid
     */
    inline dtype node_get_data(ICHI_ELLIST_PTYPE h) const {
        if (eptr_invalid(h))
            // [ERROR] [FIXME]
            return dtype {};
        return (pool + h)->data;
    }
    /**
     * @brief Retrieves the index of the prev node in the linked list
     * @param h The index of the current node
     * @return The index of the prev node, or ICHI_ELLIST_PNULL if h is invalid
     * @pre The index h should be valid and refer to an allocated node
     * @post The linked list structure remains unchanged
     * @warning Returns ICHI_ELLIST_PNULL if h is invalid
     */
    inline ICHI_ELLIST_PTYPE node_get_prev(ICHI_ELLIST_PTYPE h) const {
        if (eptr_invalid(h))
            // [ERROR] [FIXME]
            return ICHI_ELLIST_PNULL;
        return (pool + h)->prev;
    }
    /**
     * @brief Retrieves the index of the next node in the linked list
     * @param h The index of the current node
     * @return The index of the next node, or ICHI_ELLIST_PNULL if h is invalid
     * @pre The index h should be valid and refer to an allocated node
     * @post The linked list structure remains unchanged
     * @warning Returns ICHI_ELLIST_PNULL if h is invalid
     */
    inline ICHI_ELLIST_PTYPE node_get_next(ICHI_ELLIST_PTYPE h) const {
        if (eptr_invalid(h))
            // [ERROR] [FIXME]
            return ICHI_ELLIST_PNULL;
        return (pool + h)->next;
    }
    /**
     * @brief Sets the data value of a specified node
     * @param h The index of the node to modify
     * @param d The new data value to store in the node
     * @pre The index h should be valid and refer to an allocated node
     * @post The node's data is updated to the new value if h is valid
     * @warning If h is invalid, function returns without effect
     */
    inline void node_set_data(ICHI_ELLIST_PTYPE h, dtype d) {
        if (eptr_invalid(h))
            // [ERROR] [FIXME]
            return;
        (pool + h)->data = d;
    }
    /**
     * @brief Updates the prev node pointer of a specified node
     * @param h The index of the node to modify
     * @param q The index of the new prev node
     * @pre The index h should be valid and refer to an allocated node
     * @post The node's prev pointer is updated to q if h is valid
     * @warning If h is invalid, function returns without effect
     * @note This function only updates the prev pointer of node h, it doesn't maintain bidirectional consistency
     */
    inline void node_set_prev(ICHI_ELLIST_PTYPE h, ICHI_ELLIST_PTYPE q) {
        if (eptr_invalid(h))
            // [ERROR] [FIXME]
            return;
        (pool + h)->prev = q;
    }
    /**
     * @brief Updates the next node pointer of a specified node
     * @param h The index of the node to modify
     * @param q The index of the new next node
     * @pre The index h should be valid and refer to an allocated node
     * @post The node's next pointer is updated to q if h is valid
     * @warning If h is invalid, function returns without effect
     * @note This function only updates the next pointer of node h, it doesn't maintain bidirectional consistency
     */
    inline void node_set_next(ICHI_ELLIST_PTYPE h, ICHI_ELLIST_PTYPE q) {
        if (eptr_invalid(h))
            // [ERROR] [FIXME]
            return;
        (pool + h)->next = q;
    }
    // Other Utilities
    /**
     * @brief Showing the Limit of the Pool
     */
    ICHI_ELLIST_PTYPE pool_limit() const {
        return n_limit;
    }
};
/**
 * @brief Generally Initializing a Nodes' Pool & Allocating Memory for a Pool & its Stack-styled Freelist
 * @param size_alloc The size of the pool to allocate (number of nodes)
 * @pre size_alloc > 0 and neither pool nor fsl have been allocated yet
 * @post A new pool of size_alloc nodes is created and initialized
 * @note All nodes are initially marked as unoccupied with null prev/next pointers
 * @warning Will return early without effect if pool is already initialized or size_alloc <= 0
 */
template <typename dtype> inline
void EL_Nodespool<dtype>::init_nodespool(ICHI_ELLIST_PTYPE size_alloc) {
    if (pool != nullptr || fsl != nullptr)
        /**
         * [ERROR] The pool has already been constructed.
         */
        return;
    if (size_alloc <= 0)
        /**
         * [ERROR] The input of `size_alloc` is valid.
         */
        return;
    //pool = (node *)calloc(size_alloc , sizeof(node));
    //pool = (node *)malloc(size_alloc * sizeof(node));
    pool = new node[size_alloc];
    fsl  = new ICHI_ELLIST_PTYPE[size_alloc];
    // Initializing the Nodes' Array of a new Pool
    for (ICHI_ELLIST_PTYPE k = 0; k != size_alloc; k++) {
        (pool + k)->occupied = false;
        (pool + k)->prev = ICHI_ELLIST_PNULL;
        (pool + k)->next = ICHI_ELLIST_PNULL;
        *(fsl + k) = ICHI_ELLIST_PNULL;
    }
    n_limit = size_alloc;
}
/**
 * @brief Allocates a place in the pool for a new node
 * @return ICHI_ELLIST_PTYPE Index of the allocated node position, or ICHI_ELLIST_PNULL if allocation fails
 * @pre The nodespool has been properly initialized
 * @post A node position is marked as occupied and ready for use
 * @note Allocation prioritizes reusing freed positions from the freelist stack before allocating new positions
 * @warning Returns ICHI_ELLIST_PNULL if no positions are available (both freelist and new positions exhausted)
 */
template <typename dtype> inline
ICHI_ELLIST_PTYPE EL_Nodespool<dtype>::node_alloc() {
    if (fsl_t > 0) {
        (pool + *(fsl + --fsl_t))->occupied = true;
        return *(fsl + fsl_t);
    } else if (k_newest < n_limit) {
        (pool + k_newest)->occupied = true;
        return k_newest++;
    } else
        /**
         * [ERROR] In the case that
         *  there's no empty position for a new node,
         *  the function just returns a "pointer" of NULL.
         * [FIXME] Add some exception-catching methods.
         */
        return ICHI_ELLIST_PNULL;
}
/**
 * @brief Deallocates a node position in the pool, making it available for reuse
 * @param h The index of the node to free
 * @pre The index h is valid and refers to an occupied node
 * @post The node at index h is marked as unoccupied and its position is added to the freelist
 * @note The freed position will be reused in LIFO order by subsequent node_alloc calls
 * @warning If h is invalid or the node is already freed, the function returns without effect
 */
template <typename dtype> inline
void EL_Nodespool<dtype>::node_free(ICHI_ELLIST_PTYPE h) {
    if (eptr_invalid(h))
        /**
         * [ERROR] In case that "index" `h` is invalid,
         *  do nothing instead of some complicated operations.
         * [FIXME]
         */
        return;
    if ((pool + h)->occupied) {
        *(fsl + (fsl_t++)) = h;
        (pool + h)->occupied = false;
    } else
        /**
         * [ERROR] In case that the Node of "index" `h`
         *  has been already released...
         * [FIXME]
         */
        return;
}
/**
 * @brief De-allocating Memory for a Pool & its Freelist
 */
template <typename dtype> EL_Nodespool<dtype>::~EL_Nodespool() {
    // free(pool);
    delete [] pool;
    // free(fsl)
    delete [] fsl;
}
/**
 * @brief Class of a Doubly-linked List
 *  with an Array-emulated Nodespool
 */
template <typename dtype=ICHI_ELLIST_DTYPE>
class ELList {
private:
    EL_Nodespool<dtype> nodespool;
    /* data */
    ICHI_ELLIST_PTYPE num_nodes, roht; // ROot as Head & Tail
    // General Constructor of Nodespool
    void init_llist(ICHI_ELLIST_PTYPE);
    // Sensitive Node Operations
    ICHI_ELLIST_PTYPE node_insert(dtype, ICHI_ELLIST_PTYPE, ICHI_ELLIST_PTYPE);
    /**
     * @brief Inserts a new node at the `next` position of a specified node
     * @param d The data value to store in the new node
     * @param q The index of the node at the `next` position of which to insert
     * @return ICHI_ELLIST_PTYPE The index of the newly inserted node, or ICHI_ELLIST_PNULL if insertion fails
     * @pre The index q must be valid and refer to an existing node
     * @post A new node is inserted immediately at the `next` position of node q
     * @note Maintains the doubly-linked structure by updating relevant pointers
     * @warning Returns ICHI_ELLIST_PNULL if q is invalid or if node allocation fails
     */
    ICHI_ELLIST_PTYPE node_insert_next(dtype d, ICHI_ELLIST_PTYPE q) {
        return node_insert(d, q, nodespool.node_get_next(q));
    }
    /**
     * @brief Inserts a new node at the `prev` position of a specified node
     * @param d The data value to store in the new node
     * @param q The index of the node at the `prev` position of which to insert
     * @return ICHI_ELLIST_PTYPE The index of the newly inserted node, or ICHI_ELLIST_PNULL if insertion fails
     * @pre The index q must be valid and refer to an existing node
     * @post A new node is inserted immediately at the `prev` position of node q
     * @note Maintains the doubly-linked structure by updating relevant pointers
     * @warning Returns ICHI_ELLIST_PNULL if q is invalid or if node allocation fails
     */
    ICHI_ELLIST_PTYPE node_insert_prev(dtype d, ICHI_ELLIST_PTYPE q) {
        return node_insert(d, nodespool.node_get_prev(q), q);
    }
    void node_remove(ICHI_ELLIST_PTYPE);
public:
    /**
     * @brief Constructs a new doubly-linked list with specified capacity
     * @param size_alloc The maximum number of nodes that can be stored in the list
     * @pre size_alloc > 0
     * @post Creates an empty list with a dummy root node and specified capacity
     * @note The actual available capacity will be size_alloc - 1 due to the dummy root node
     */
    ELList(ICHI_ELLIST_PTYPE size_alloc) {
        init_llist(size_alloc);
    }
    /**
     * @brief Default constructor creating a doubly-linked list with default capacity
     * @pre None
     * @post Creates an empty list with a dummy root node and default capacity
     * @note The actual available capacity will be ICHI_ELLIST_LENGTH_DEFAULT - 1
     */
    ELList() {
        init_llist(ICHI_ELLIST_LENGTH_DEFAULT);
    }
    //~ELList();
    /**
     * @brief Appending a new Node with specified Data value
     *  at the "tail" of the List
     */
    inline ICHI_ELLIST_PTYPE list_append_tail(dtype d) {
        return node_insert_prev(d, roht);
    }
    /**
     * @brief Appending a new Node with specified Data value
     *  at the "head" of the List
     */
    inline ICHI_ELLIST_PTYPE list_append_head(dtype d) {
        return node_insert_next(d, roht);
    }
    // Other Utilities
    /**
     * @brief Getting the Data of a Specified Node, via
     *  Calling `node_get_data` of the Member `nodespool`
     */
    inline dtype pool_get_data(ICHI_ELLIST_PTYPE h) const {
        return nodespool.node_get_data(h);
    }
    /**
     * @brief Getting the Prev Node of a Specified Node, via
     *  Calling `node_get_prev` of the Member `nodespool`
     */
    inline ICHI_ELLIST_PTYPE pool_get_prev(ICHI_ELLIST_PTYPE h) const {
        return nodespool.node_get_prev(h);
    }
    /**
     * @brief Getting the Next Node of a Specified Node, via
     *  Calling `node_get_next` of the Member `nodespool`
     */
    inline ICHI_ELLIST_PTYPE pool_get_next(ICHI_ELLIST_PTYPE h) const {
        return nodespool.node_get_next(h);
    }
    /**
     * @brief Showing the Size Limit of the List, via Calling
     *  `pool_limit` of the Member `nodespool`
     */
    inline ICHI_ELLIST_PTYPE size_limit() const {
        return nodespool.pool_limit() - 1;
    }
    /**
     * @brief Showing the Size that the List currently occupies.
     */
    inline ICHI_ELLIST_PTYPE size_current() const { return num_nodes; }
    /**
     * @brief Showing if the List is Empty
     */
    inline bool list_empty() const { return num_nodes == 0; }
    /**
     * @brief Showing if the List is Full
     */
    inline bool list_full() const {
        return num_nodes == size_limit();
    }
};
/**
 * @brief Initializes a doubly-linked list with an array-emulated nodespool
 * @param size_alloc The maximum number of nodes that can be stored in the list
 * @pre size_alloc > 0
 * @post Creates and initializes the nodespool and sets up the dummy root node
 * @note The root node (roht) serves as both head and tail in a circular implementation
 */
template <typename dtype> inline
void ELList<dtype>::init_llist(ICHI_ELLIST_PTYPE size_alloc) {
    num_nodes = 0;
    // Reserve a Position for the Node `roht`
    nodespool.init_nodespool(size_alloc + 1);
    roht = nodespool.node_alloc();
    nodespool.node_set_next(roht, roht);
    nodespool.node_set_prev(roht, roht);
}
/**
 * @brief Inserts a new node with specified data value between two existing nodes
 * @param d The data value to store in the new node
 * @param q The index of the node before the insertion point
 * @param p The index of the node after the insertion point
 * @return ICHI_ELLIST_PTYPE The index of the newly inserted node, or ICHI_ELLIST_PNULL if insertion fails
 * @pre Indices q and p must be valid and refer to existing nodes
 * @post A new node is allocated and inserted between nodes q and p
 * @note Updates both prev and next pointers to maintain bidirectional linkage
 * @warning Returns ICHI_ELLIST_PNULL if q or p are invalid or if node allocation fails
 */
template <typename dtype> inline
ICHI_ELLIST_PTYPE ELList<dtype>::node_insert(dtype d, ICHI_ELLIST_PTYPE q, ICHI_ELLIST_PTYPE p) {
    if (nodespool.eptr_invalid(q) || nodespool.eptr_invalid(p))
        // [ERROR] [FIXME]
        return ICHI_ELLIST_PNULL;
    ICHI_ELLIST_PTYPE h = nodespool.node_alloc();
    nodespool.node_set_data(h, d);
    nodespool.node_set_prev(h, q);
    nodespool.node_set_next(h, p);
    nodespool.node_set_prev(p, h);
    nodespool.node_set_next(q, h);
    num_nodes++;
    return h;
}
/**
 * @brief Removes a node from the list and frees its memory in the pool
 * @param h The index of the node to remove
 * @pre The index h must be valid and refer to an existing node, and must not be the root node
 * @post The node is removed from the list and its memory is returned to the pool
 * @note Updates the prev and next pointers of adjacent nodes to maintain list integrity
 * @warning If h is invalid or refers to the root node, function returns without effect
 */
template <typename dtype> inline
void ELList<dtype>::node_remove(ICHI_ELLIST_PTYPE h) {
    if (nodespool.eptr_invalid(h))
        // [ERROR] [FIXME]
        return;
    if (h == roht)
        // [ERROR] [FIXME]
        return;
    ICHI_ELLIST_PTYPE h_prev = nodespool.node_get_prev(h);
    ICHI_ELLIST_PTYPE h_next = nodespool.node_get_next(h);
    nodespool.node_set_next(h_prev, h_next);
    nodespool.node_set_prev(h_next, h_prev);
    nodespool.node_set_next(h, ICHI_ELLIST_PNULL);
    nodespool.node_set_prev(h, ICHI_ELLIST_PNULL);
    nodespool.node_free(h);
}
} // namespace ichi
#endif    // ICHI_ELLIST_H__1243B485_F125_45CE_A34B_344377E8460C__INCLUDED_