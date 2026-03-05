/* EINA - EFL data type library
 * Copyright (C) 2002-2008 Carsten Haitzler, Vincent Torri
 *
 * This library is a free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library;
 * if not, see <http://www.gnu.org/licenses/>.
 */

#ifndef EINA_INLIST_H_
#define EINA_INLIST_H_

#include "eina_types.h"
#include "eina_iterator.h"
#include "eina_accessor.h"
#include <stddef.h>

/**
 * @page eina_inlist_01_example_page Eina_Inlist basic usage
 * @dontinclude eina_inlist_01.c
 *
 * To see the full source for this example, click here: @ref
 * eina_inlist_01_c
 *
 * As explained before, inline lists mean its nodes pointers are part of the same
 * memory block/blob. This is done by using the macro @ref EINA_INLIST inside the
 * data structure that is used:
 *
 * @skip struct
 * @until };
 *
 * The resulting node representing this struct can be exemplified by the
 * following picture:
 *
 * @image html eina_inlist-node_eg1-my-struct.png
 * @image rtf eina_inlist-node_eg1-my-struct.png
 * @image latex eina_inlist-node_eg1-my-struct.eps
 *
 * Let's define a comparison function that can be used later during the
 * sorting of the list:
 *
 * @skip int
 * @until }
 *
 * The @ref Eina_Inlist can be used in exactly the same way as @ref Eina_List when
 * appending, prepending, and removing items. But since we already have the node
 * pointers inside the structure, they need to be retrieved with the macro @ref
 * EINA_INLIST_GET :
 *
 * @skip malloc
 * @until append
 *
 * Notice that @ref eina_inlist_append always receives the head of the list as the
 * first argument, and its return value should be used as the list pointer
 * (head):
 *
 * @skip malloc
 * @until append
 *
 * After appending 3 items, the list should now look similar to this:
 *
 * @image html eina_inlist-node_eg1-inlist.png
 * @image rtf eina_inlist-node_eg1-inlist.png
 * @image latex eina_inlist-node_eg1-inlist.eps width=\textwidth
 *
 * The macro @ref EINA_INLIST_FOREACH can be used to iterate over the list:
 *
 * @skip printf
 * @until cur->a
 *
 * @ref eina_inlist_promote(), @ref eina_inlist_demote(), @ref
 * eina_inlist_append_relative(), and similar functions work in the same way
 * as @ref Eina_List :
 *
 * @skip eina_inlist_promote
 * @until eina_inlist_demote
 *
 * Now let's use the @c sort_cb function declared above to sort our list:
 *
 * @skipline eina_inlist_sort
 *
 * Removing an element from the inlist is also similar to @ref Eina_List :
 *
 * @skip inlist_remove
 * @until free
 *
 * Another way of walking through the inlist:
 *
 * @skip for
 * @until }
 *
 * Notice that in the previous piece of code, since we only had pointers to
 * the inlist nodes, we had to use the @ref EINA_INLIST_CONTAINER_GET macro
 * that return the pointer to the entire structure. Of course, in this case
 * it is same as the list pointer, since the @ref EINA_INLIST macro is used
 * in the beginning of the structure.
 *
 * Now to finish this example, lets delete this list:
 *
 * @skip while
 * @until }
 */

/**
 * @page eina_inlist_02_example_page Eina_Inlist advanced usage - lists and inlists
 * @dontinclude eina_inlist_02.c
 *
 * This example describes the usage of @ref Eina_Inlist mixed with @ref
 * Eina_List . We create and add elements to an inlist, and the even members
 * are also added to a normal list. Later we remove the elements divisible by 3
 * from this normal list.
 *
 * The struct that is going to be used is same as the one used in @ref
 * eina_inlist_01_example_page , since we still need the @ref EINA_INLIST macro to
 * declare the inlist node info:
 *
 * @skip struct
 * @until };
 *
 * The resulting node representing this struct can be exemplified by the
 * following picture:
 *
 * @image html eina_inlist-node_eg2-my-struct.png
 * @image rtf eina_inlist-node_eg2-my-struct.png
 * @image latex eina_inlist-node_eg2-my-struct.eps
 *
 * Now we need some pointers and auxiliar variables that can help us iterate over
 * the lists:
 *
 * @skip struct
 * @until l_next;
 *
 * Allocating 100 elements and putting them into an inlist, and the even
 * elements also go to the normal list:
 *
 * @skip for
 * @until }
 *
 * After this point, what we have are two distinct lists that share some
 * elements. The first list (inlist) is defined by the pointers inside the
 * elements data structure, while the second list (normal list) has its own node
 * data structure that is kept outside of the elements.
 *
 * The two lists, sharing some elements, can be represented by the following
 * picture:
 *
 * @image html eina_inlist-node_eg2-list-inlist.png
 * @image rtf eina_inlist-node_eg2-list-inlist.png
 * @image latex eina_inlist-node_eg2-list-inlist.eps width=\textwidth
 *
 * Accessing both lists is done normally, as if they didn't have any elements in
 * common:
 *
 * @skip printf
 * @until eina_list_count
 *
 * We can remove elements from the normal list, but we just don't free them
 * because they are still stored in the inlist:
 *
 * @skip EINA_LIST_FOREACH_SAFE
 * @until eina_list_count
 *
 * To finish this example, we need to free both lists, we can't just free all
 * elements from the second list (normal list) because they are still being used
 * in the inlist. So we first discard the normal list without freeing its
 * elements, then we free all elements in the inlist (that contains all elements
 * allocated until now):
 *
 * @skip eina_list_free
 * @until }
 *
 * Here is the full source code for this example: @ref eina_inlist_02_c
 */

/**
 * @page eina_inlist_03_example_page Eina_Inlist advanced usage - multi-inlists
 * @dontinclude eina_inlist_03.c
 *
 * This example describes the usage of multiple inlists storing the same data.
 * It means that some data may appear in more than one inlist at the same time.
 * We demonstrate this by creating an inlist with 100 numbers, and adding
 * the odd numbers to the second inlist, then removing the numbers divisible by 3
 * from the second list.
 *
 * To accomplish this, it is necessary to have two inlist pointers in the struct
 * that is going to be stored. We are using the default inlist member @ref
 * EINA_INLIST, and adding another member @c even that is of type @ref
 * Eina_Inlist too:
 *
 * @skip struct
 * @until };
 *
 * The representation for this struct is:
 *
 * @image html eina_inlist-node_eg3-my-struct.png
 * @image rtf eina_inlist-node_eg3-my-struct.png
 * @image latex eina_inlist-node_eg3-my-struct.eps
 *
 * And we define some convenience macros that are equivalent to @ref
 * EINA_INLIST_GET and @ref EINA_INLIST_CONTAINER_GET :
 *
 * @skip define
 * @until offsetof
 *
 * We need two pointers, one for each list, and a pointer that is used as
 * an iterator:
 *
 * @skipline Eina_Inlist
 *
 * Now we allocate and add every number from 0 to 99 to the first list. This
 * nodes data also has the @ref Eina_Inlist node info for the second list (@c
 * even). We use this to add just the even numbers to the second list, the
 * @c list_even. Also notice that we are using our macro @c EVEN_INLIST_GET to
 * get the pointer to the even list node info:
 *
 * @skip for
 * @until }
 *
 * And the resulting lists is as follows:
 *
 * @image html eina_inlist-node_eg3-two-inlists.png
 * @image rtf eina_inlist-node_eg3-two-inlists.png
 * @image latex eina_inlist-node_eg3-two-inlists.eps width=\textwidth
 *
 * For the first list, we can use the macro @ref EINA_INLIST_FOREACH to iterate
 * over its elements:
 *
 * @skip FOREACH
 * @until printf
 *
 * But for the second list, we have to do it manually. Of course, we could create
 * a similar macro to @ref EINA_INLIST_FOREACH, but since this macro is more
 * complex than the other two and we are using it only once, it's better to just
 * do it manually:
 *
 * @skip for
 * @until }
 *
 * Let's just check whether the two lists have the expected number of elements:
 *
 * @skip list count
 * @until list_even count
 *
 * And removing the numbers divisible by 3 only from the second list:
 *
 * @skip itr
 * @until list_even count
 *
 * Now that we don't need the two lists anymore, we can just free all the items.
 * Since all of the allocated data is put into the first list, and both lists
 * are made of pointers to the data structures, we can free only the
 * first list (that contains all the elements) and the second list goes
 * with it:
 *
 * @skip while
 * @until free
 *
 * To see the full source code for this example, click here: @ref
 * eina_inlist_03_c
 *
 */

/**
 * @page eina_inlist_01_c eina_inlist_01.c Eina_Inlist basic usage source
 * @include eina_inlist_01.c
 */

/**
 * @page eina_inlist_02_c eina_inlist_02.c Eina_Inlist advanced usage - lists and inlists source
 * @include eina_inlist_02.c
 */

/**
 * @page eina_inlist_03_c eina_inlist_03.c Eina_Inlist advanced usage - multi-inlists source
 * @include eina_inlist_03.c
 */

/**
 * @defgroup Eina_Inline_List_Group Inline List
 * @ingroup Eina_Containers_Group
 *
 * @brief These functions provide inline list management.
 *
 * Inline lists mean its nodes pointers are part of the same memory as
 * the data. This has the benefit of fragmenting less memory and avoiding
 * @c node->data indirection, but has the drawback of higher cost for some
 * common operations like count and sort.
 *
 * It is possible to have inlist nodes to be part of regular lists, created with
 * @ref eina_list_append() or @ref eina_list_prepend(). It's also possible to
 * have a structure with two inlist pointers, thus being part of two different
 * inlists at the same time, but the current convenience macros that are provided won't
 * work for both of them. Consult @ref inlist_advanced for more info.
 *
 * Inline lists have their purposes, but if you don't know what those purposes are, go with
 * regular lists instead.
 *
 * Tip: When using inlists in more than one place (that is, passing them around
 * functions or keeping a pointer to them in a structure) it's is better
 * to keep a pointer to the first container, and not a pointer to the first
 * inlist item (mostly they are the same, but that's not always correct).
 * This lets the compiler do type checking and lets the programmer know
 * exactly what type this list is.
 *
 * A simple example demonstrating the basic usage of an inlist can be found
 * here: @ref eina_inlist_01_example_page
 *
 * @section inlist_algo Algorithm
 *
 * The basic structure can be represented by the following picture:
 *
 * @image html eina_inlist-node.png
 * @image rtf eina_inlist-node.png
 * @image latex eina_inlist-node.eps
 *
 * One data structure also has node information with three pointers:
 * @a prev, @a next, and @a last. The @a last pointer is just valid for the first
 * element (the list head), otherwise each insertion in the list has to
 * be done by updating every node with the correct pointer. This means that it's
 * very important to keep a pointer to the first element of the list,
 * since it is the only one that has the correct information to allow a proper
 * O(1) append to the list.
 *
 * @section inlist_perf Performance
 *
 * Due to the nature of the inlist, there's no accounting information, and no
 * easy access to the last element of each list node. This means that @ref
 * eina_inlist_count() is order-N, while @ref eina_list_count() is order-1 (constant
 * time).
 *
 * @section inlist_advanced Advanced Usage
 *
 * The basic usage considers a struct that has the user data, and also
 * has the inlist node information (prev, next, and last pointers) created with
 * @ref EINA_INLIST during struct declaration. This allows one to use the
 * convenience macros @ref EINA_INLIST_GET(), @ref EINA_INLIST_CONTAINER_GET(),
 * @ref EINA_INLIST_FOREACH(), and so on. This happens because the @ref EINA_INLIST
 * macro declares a struct member with the name @a __inlist, and all the other
 * macros assume that this struct member has this name.
 *
 * It may be the case that someone needs to have some inlist nodes added to a
 * @ref Eina_List too. If this happens, the inlist nodes can be added to the
 * @ref Eina_List without any problem. This example demonstrates this case:
 * @ref eina_inlist_02_example_page
 *
 * It's also possible to have data that is part of two different inlists.
 * If this is the case, then it won't be possible to use convenience macros
 * for both of the lists. It is necessary to create a new set of macros that
 * allow access to the second list node info. An example for this usage can
 * be found here:
 * @ref eina_inlist_03_example_page
 *
 * List of examples:
 * @li @ref eina_inlist_01_example_page
 * @li @ref eina_inlist_02_example_page
 * @li @ref eina_inlist_03_example_page
 *
 * @{
 */

/**
 * @typedef Eina_Inlist
 * @brief The structure type for an inlined list type.
 */
typedef struct _Eina_Inlist Eina_Inlist;

/**
 * @typedef Eina_Inlist_Sorted_State
 * @brief The structure type for the state of a sorted Eina_Inlist.
 * @since 1.1.0
 */
typedef struct _Eina_Inlist_Sorted_State Eina_Inlist_Sorted_State;

/**
 * @struct _Eina_Inlist
 * @brief The structure type for an Inlined list type.
 */
struct _Eina_Inlist
{
   Eina_Inlist *next; /**< Next node */
   Eina_Inlist *prev; /**< Previous node */
   Eina_Inlist *last; /**< Last node */
};
/** Definition used for declaring an inlist member in a struct */
#define EINA_INLIST Eina_Inlist __in_list
/** Definition of the utility macro to get the inlist object of a struct */
#define EINA_INLIST_GET(Inlist)         (& ((Inlist)->__in_list))
/** Definition of the utility macro to get the container object of an inlist */
#define EINA_INLIST_CONTAINER_GET(ptr,                          \
                                  type) ((type *)((char *)ptr - \
                                                  offsetof(type, __in_list)))


/**
 * @brief Adds a new node to the end of a list.
 *
 * @details  This code is meant to be fast: appends are O(1) and do not
 *           walk through @a in_list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a in_item is considered to be in no list. If it has been in another
 *          list before, eina_inlist_remove() it before adding. No
 *          check of @a new_l prev and next pointers is done, so it's safe
 *          to have them uninitialized.
 *
 * @param[in] in_list The existing list head, otherwise @c NULL to create a new list
 * @param[in] in_item new The list node, must not be @c NULL
 *
 * @return The new list head \n
 *         Use it and not @a in_list anymore.
 */
EAPI Eina_Inlist *eina_inlist_append(Eina_Inlist *in_list,
                                     Eina_Inlist *in_item) EINA_ARG_NONNULL(2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Adds a new node to the beginning of the list.
 *
 * @details This code is meant to be fast: appends are O(1) and do not
 *          walk through @a in_list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a new_l is considered to be in no list. If it has been in another
 *          list before, eina_inlist_remove() it before adding. No
 *          check of @a new_l prev and next pointers is done, so it's safe
 *          to have them uninitialized.
 *
 * @param[in] in_list The existing list head, otherwise @c NULL to create a new list
 * @param[in] in_item The new list node, must not be @c NULL
 *
 * @return The new list head \n
 *         Use it and not @a in_list anymore.
 */
EAPI Eina_Inlist *eina_inlist_prepend(Eina_Inlist *in_list,
                                      Eina_Inlist *in_item) EINA_ARG_NONNULL(2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Adds a new node after the given relative item in the list.
 *
 * @details This code is meant to be fast: appends are O(1) and do not
 *          walk through @a in_list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a in_item_l is considered to be in no list. If it has been in another
 *          list before, eina_inlist_remove() it before adding. No
 *          check of @a in_item prev and next pointers is done, so it's safe
 *          to have them uninitialized.
 *
 * @remarks @a in_relative is considered to be inside @a in_list, no checks are
 *          done to confirm that and giving nodes from different lists
 *          leads to problems. Setting @a in_relative to @c NULL is the same as
 *          eina_list_append().
 *
 * @param[in] in_list The existing list head, otherwise @c NULL to create a new list
 * @param[in] in_item new The list node, must not be @c NULL
 * @param[in] in_relative The reference node, @a in_item is added after it
 *
 * @return The new list head \n
 *         Use it and not @a list anymore.
 */
EAPI Eina_Inlist *eina_inlist_append_relative(Eina_Inlist *in_list,
                                              Eina_Inlist *in_item,
                                              Eina_Inlist *in_relative) EINA_ARG_NONNULL(2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Adds a new node before the given relative item in the list.
 *
 * @details This code is meant to be fast: appends are O(1) and do not
 *          walk through @a in_list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a in_item is considered to be in no list. If it has been in another
 *          list before, eina_inlist_remove() it before adding. No
 *          check of @a in_item prev and next pointers is done, so it's safe
 *          to have them uninitialized.
 *
 * @remarks @a in_relative is considered to be inside @a in_list, no checks are
 *          done to confirm that and giving nodes from different lists
 *          leads to problems. Setting @a in_relative to @c NULL is the same as
 *          eina_list_prepend().
 *
 * @param[in] in_list The existing list head, otherwise @c NULL to create a new list
 * @param[in] in_item new The list node, must not be @c NULL
 * @param[in] in_relative The reference node, @a in_item is added before it
 *
 * @return The new list head \n
 *         Use it and not @a in_list anymore.
 */
EAPI Eina_Inlist *eina_inlist_prepend_relative(Eina_Inlist *in_list,
                                               Eina_Inlist *in_item,
                                               Eina_Inlist *in_relative) EINA_ARG_NONNULL(2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Removes a node from the list.
 *
 * @details This code is meant to be fast: appends are O(1) and do not
 *          walk through @a list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a in_item is considered to be inside @a in_list, no checks are
 *          done to confirm that and giving nodes from different lists
 *          lead to problems, especially if @a in_item is the head since
 *          it is different from @a list and the wrong new head is
 *          returned.
 *
 * @param[in] in_list The existing list head, must not be @c NULL
 * @param[in] in_item The existing list node, must not be @c NULL
 *
 * @return The new list head \n
 *         Use it and not @a list anymore.
 */
EAPI Eina_Inlist   *eina_inlist_remove(Eina_Inlist *in_list,
                                       Eina_Inlist *in_item) EINA_ARG_NONNULL(1, 2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Finds a given node in the list, returns itself if found, @c NULL if not.
 *
 * @details This is an expensive call and has O(n) cost, possibly
 *          walking the whole list.
 *
 * @since_tizen 2.3
 *
 * @param[in] in_list The existing list to search @a in_item in, must not be @c NULL
 * @param[in] in_item The item to search for, must not be @c NULL
 *
 * @return @a in_item if found, @c NULL if not
 */
EAPI Eina_Inlist   *eina_inlist_find(Eina_Inlist *in_list,
                                     Eina_Inlist *in_item) EINA_ARG_NONNULL(2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Moves an existing node to the beginning of the list.
 *
 * @details This code is meant to be fast: appends are O(1) and do not
 *          walk through @a list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a item is considered to be inside @a list. No checks are
 *          done to confirm this, and giving nodes from different lists
 *          leads to problems.
 *
 * @param[in] list The existing list head, otherwise @c NULL to create a new list
 * @param[in] item The list node to move to the beginning (head), must not be @c NULL
 *
 * @return The new list head \n
 *         Use it and not @a list anymore.
 */
EAPI Eina_Inlist   *eina_inlist_promote(Eina_Inlist *list,
                                        Eina_Inlist *item) EINA_ARG_NONNULL(1, 2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Moves an existing node to the end of the list.
 *
 * @details This code is meant to be fast: appends are O(1) and do not
 *          walk through @a list.
 *
 * @since_tizen 2.3
 *
 * @remarks @a item is considered to be inside @a list. No checks are
 *          done to confirm this, and giving nodes from different lists
 *          leads to problems.
 *
 * @param[in] list The existing list head, otherwise @c NULL to create a new list
 * @param[in] item The list node to move to the end (tail), must not be @c NULL
 *
 * @return The new list head \n
 *         Use it and not @a list anymore.
 */
EAPI Eina_Inlist   *eina_inlist_demote(Eina_Inlist *list,
                                       Eina_Inlist *item) EINA_ARG_NONNULL(1, 2) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Gets the count of the number of items in a list.
 *
 * @details This function returns the number of members that @a list contains. If the
 *          @a list is @c NULL, @c 0 is returned.
 *
 * @since_tizen 2.3
 *
 * @remarks This is an order-N operation and so the time depends
 *          on the number of elements in the list, so it might become
 *          slow for big lists.
 *
 * @param[in] list The list whose count to return
 * @return The number of members in the list
 *
 */
EAPI unsigned int   eina_inlist_count(const Eina_Inlist *list) EINA_WARN_UNUSED_RESULT;


/**
 * @brief Returns a new iterator associated to @a list.
 *
 * @details This function returns a newly allocated iterator associated to @a
 *          in_list. If @a in_list is @c NULL or the count member of @a in_list is less than
 *          or equal to @c 0, this function still returns a valid iterator that
 *          always returns @c false on a call to eina_iterator_next(), thus keeping the API
 *          sane.
 *
 * @since_tizen 2.3
 *
 * @remarks If the memory cannot be allocated, @c NULL is returned
 *          and #EINA_ERROR_OUT_OF_MEMORY is set. Otherwise, a valid iterator
 *          is returned.
 *
 * @remarks If the list structure changes then the iterator becomes
 *          invalid, and if you add or remove nodes the iterator's
 *          behavior is undefined, and your program may crash.
 *
 * @param[in] in_list The list
 * @return A new iterator
 *
 */
EAPI Eina_Iterator *eina_inlist_iterator_new(const Eina_Inlist *in_list) EINA_MALLOC EINA_WARN_UNUSED_RESULT;

/**
 * @brief Returns a new accessor associated to the list.
 *
 * @details This function returns a newly allocated accessor associated to
 *          @a in_list. If @a in_list is @c NULL or the count member of @a in_list is
 *          less than or equal to @c 0, this function returns @c NULL. If the memory cannot
 *          be allocated, @c NULL is returned and #EINA_ERROR_OUT_OF_MEMORY is
 *          set. Otherwise, a valid accessor is returned.
 *
 * @since_tizen 2.3
 *
 * @param[in] in_list The list
 * @return A new accessor
 *
 */
EAPI Eina_Accessor *eina_inlist_accessor_new(const Eina_Inlist *in_list) EINA_MALLOC EINA_WARN_UNUSED_RESULT;

/**
 * @brief Inserts a new node into a sorted list.
 *
 * @details This function inserts items into a linked list assuming it is
 *          sorted and the result is sorted. If @a list is @c NULLL, @a item
 *          is returned. On success, a new list pointer that should be
 *          used in place of the one given to this function is
 *          returned. Otherwise, the old pointer is returned.
 *
 * @since 1.1.0
 *
 * @since_tizen 2.3
 *
 * @remarks Average/worst case performance is O(log2(n)) comparisons (calls to @a func). 
 *          As said in eina_list_search_sorted_near_list(),
 *          lists do not have O(1) access time, so walking to the correct node
 *          can be costly, consider worst case to be almost O(n) pointer
 *          dereference (list walk).
 *
 * @param[in] list The given linked list, @b must be sorted
 * @param[in] item The list node to insert, must not be @c NULL
 * @param[in] func The function called for the sort
 * @return A list pointer
 *
 * @see eina_error_get()
 */
EAPI Eina_Inlist *eina_inlist_sorted_insert(Eina_Inlist *list, Eina_Inlist *item, Eina_Compare_Cb func) EINA_ARG_NONNULL(2, 3) EINA_WARN_UNUSED_RESULT;

/**
 * @brief Creates a state with the valid data in it.
 *
 * @since 1.1.0
 *
 * @since_tizen 2.3
 *
 * @return A valid Eina_Inlist_Sorted_State
 *
 * @see eina_inlist_sorted_state_insert()
 */
EAPI Eina_Inlist_Sorted_State *eina_inlist_sorted_state_new(void);

/**
 * @brief Forces an Eina_Inlist_Sorted_State to match the content of a list.
 *
 * @details This function is useful if you didn't use eina_inlist_sorted_state_insert() at any point,
 *          but still think you have a sorted list.
 *          It only works correctly on a sorted list.
 *
 * @since 1.1.0
 *
 * @since_tizen 2.3
 *
 * @param[in] state The state to update
 * @param[in] list The list to match
 * @return The number of items that are actually in the list
 *
 * @see eina_inlist_sorted_state_insert()
 */
EAPI int eina_inlist_sorted_state_init(Eina_Inlist_Sorted_State *state, Eina_Inlist *list);

/**
 * @brief Frees an Eina_Inlist_Sorted_State.
 *
 * @since 1.1.0
 *
 * @since_tizen 2.3
 *
 * @param[in] state The state to destroy
 *
 * @see eina_inlist_sorted_state_insert()
 */
EAPI void eina_inlist_sorted_state_free(Eina_Inlist_Sorted_State *state);

/**
 * @brief Inserts a new node into a sorted list.
 *
 * @details This function inserts an item into a linked list assuming @a state matches
 *          the exact content order of the list. It uses @a state to do a fast
 *          first step dichotomic search before starting to walk through the inlist itself.
 *          This makes this code much faster than eina_inlist_sorted_insert() as it
 *          doesn't need to walk through the list at all. The result is of course a sorted
 *          list with an updated state.. If @a list is @c NULLL, @a item
 *          is returned. On success, a new list pointer that should be
 *          used in place of the one given to this function is
 *          returned. Otherwise, the old pointer is returned.
 *
 * @since 1.1.0
 *
 * @since_tizen 2.3
 *
 * @remarks Average/worst case performance is O(log2(n)) comparisons (calls to @a func)
 *          As said in eina_list_search_sorted_near_list(),
 *          lists do not have O(1) access time, so walking to the correct node
 *          can be costly, but this version tries to minimize that by making it
 *          O(log2(n)) for a small number. After n == 256, it starts to add
 *          linear cost again. Consider worst case to be almost O(n) pointer
 *          dereference (list walk).
 *
 * @param[in] list The given linked list, @b must be sorted
 * @param[in] item The list node to insert, must not be @c NULL
 * @param[in] func The function called for the sort
 * @param[in] state The current array for an initial dichotomic search
 * @return A list pointer
 *
 *
 * @see eina_error_get()
 */
EAPI Eina_Inlist *eina_inlist_sorted_state_insert(Eina_Inlist *list,
						  Eina_Inlist *item,
						  Eina_Compare_Cb func,
						  Eina_Inlist_Sorted_State *state);
/**
 * @brief Sorts a list according to the ordering that @a func returns.
 *
 * @details This function sorts all the elements of @a head. @a func is used to
 *          compare two elements of @a head. If @a head or @a func is @c NULL,
 *          this function returns @c NULL.
 *
 * @since_tizen 2.3
 *
 * @remarks @b in-place: This changes the given list, so you should
 *          now point to the new list head that is returned by this function.
 *
 * @remarks Worst case is O(n * log2(n)) comparisons (calls to func()).
 *          That means, for 1,000,000 list  elements, sort does 20,000,000
 *          comparisons.
 *
 * Example:
 * @code
 * typedef struct _Sort_Ex Sort_Ex;
 * struct _Sort_Ex
 * {
 *   INLIST;
 *   const char *text;
 * };
 *
 * int
 * sort_cb(const Inlist *l1, const Inlist *l2)
 * {
 *    const Sort_Ex *x1;
 *    const Sort_Ex *x2;
 *
 *    x1 = EINA_INLIST_CONTAINER_GET(l1, Sort_Ex);
 *    x2 = EINA_INLIST_CONTAINER_GET(l2, Sort_Ex);
 *
 *    return(strcmp(x1->text, x2->text));
 * }
 * extern Eina_Inlist *list;
 *
 * list = eina_inlist_sort(list, sort_cb);
 * @endcode
 *
 * @param[in] head The list handle to sort
 * @param[in] func A function pointer that can handle comparing the list data nodes
 *
 * @return The new head of the list
 *
 */
EAPI Eina_Inlist *eina_inlist_sort(Eina_Inlist *head, Eina_Compare_Cb func);

/* These two macros are helpers for the _FOREACH ones, don't use them */
/**
 * @def _EINA_INLIST_OFFSET
 *
 * @since_tizen 2.3
 *
 * @param ref The reference to be used
 */
#define _EINA_INLIST_OFFSET(ref)         ((char *)&(ref)->__in_list - (char *)(ref))

#if !defined(__cplusplus)
/**
 * @def _EINA_INLIST_CONTAINER
 *
 * @since_tizen 2.3
 *
 * @param ref The reference to be used
 * @param ptr The pointer to be used
 */
#define _EINA_INLIST_CONTAINER(ref, ptr) (void *)((char *)(ptr) - \
                                                  _EINA_INLIST_OFFSET(ref))
#else
/*
 * In C++ we can't assign a "type*" pointer to void* so we rely on GCC's typeof
 * operator.
 */
#define _EINA_INLIST_CONTAINER(ref, ptr) (typeof(ref))((char *)(ptr) - \
                                                  _EINA_INLIST_OFFSET(ref))
#endif

/**
 * @def EINA_INLIST_FOREACH
 *
 * @since_tizen 2.3
 *
 * @param list The list to iterate on
 * @param it A pointer to the list item, i.e. a pointer to each item
 *           that is a part of the list.
 */
#define EINA_INLIST_FOREACH(list, it)                                     \
  for (it = NULL, it = (list ? _EINA_INLIST_CONTAINER(it, list) : NULL); it; \
       it = (EINA_INLIST_GET(it)->next ? _EINA_INLIST_CONTAINER(it, EINA_INLIST_GET(it)->next) : NULL))

/**
 * @def EINA_INLIST_FOREACH_SAFE
 *
 * @since_tizen 2.3
 *
 * @param list The list to iterate on
 * @param list2 The auxiliar Eina_Inlist variable so we can save the pointer to the
 *              next element, allowing us to free/remove the current one \n
 *              Note that this macro is safe only if the next element is not removed \n
 *              Only the current one is allowed to be removed.
 *
 * @param it A pointer to the list item, i.e. a pointer to each item
 *           that is a part of the list
 */
#define EINA_INLIST_FOREACH_SAFE(list, list2, it) \
   for (it = NULL, it = (list ? _EINA_INLIST_CONTAINER(it, list) : NULL), list2 = it ? ((EINA_INLIST_GET(it) ? EINA_INLIST_GET(it)->next : NULL)) : NULL; \
        it; \
        it = NULL, it = list2 ? _EINA_INLIST_CONTAINER(it, list2) : NULL, list2 = list2 ? list2->next : NULL)

/**
 * @def EINA_INLIST_REVERSE_FOREACH
 *
 * @since_tizen 2.3
 *
 * @param list The list to traverse in the reverse order
 * @param it A pointer to the list item, i.e. a pointer to each item
 *           that is a part of the list
 */
#define EINA_INLIST_REVERSE_FOREACH(list, it)                                \
  for (it = NULL, it = (list ? _EINA_INLIST_CONTAINER(it, list->last) : NULL); \
       it; it = (EINA_INLIST_GET(it)->prev ? _EINA_INLIST_CONTAINER(it, EINA_INLIST_GET(it)->prev) : NULL))

/**
 * @}
 */

#endif /*EINA_INLIST_H_*/
