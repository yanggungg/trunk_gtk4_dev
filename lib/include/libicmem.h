/* set tabspace4 */
/*******************************************************************************
*  (c) COPYRIGHT 2008 Intellix                                                 *
*  ALL RIGHT RESERVED                                                          *
*                                                                              *
*  Jongbin Yim,  jongbina@intellix.co.kr                                       *
********************************************************************************

REVISION HISTORY:

Date       Name           Description
__________ ______________ ______________________________________________________
04/23/2008 Jongbin Yim    Created.

................................................................................

DESCRIPTION:

  This file contains structures, definitions and API prototypes for the
  ICMEM library. This file will be provided with the ICMEM library. (paired set)

................................................................................
*/

/**
 * @file  libicmem.h
 * @brief  This file contains structures, definitions and API prototypes for the
 *  ICMEM library.
 * @remark  This file will be provided with the ICMEM library. (paired set)
 */

#ifndef	_LIBICMEM_H_
#define	_LIBICMEM_H_

/*******************************************************************************
 * includes                                                                    *
 ******************************************************************************/

/*******************************************************************************
 * defines                                                                     *
 ******************************************************************************/

#define	CMEM_DEVNAME					"/dev/cmem"

#define	CMEM_IOCALLOCHEAPPHYS_ITX		10	/**< Allocate heap memory */
#define	CMEM_IOCFREEHEAPPHYS_ITX		11	/**< Free heap memory */
#define	CMEM_IOCGETHEAPPHYS_ITX			12	/**< Get heap physical info */
#define	CMEM_IOCGETHEAPSTAT_ITX			13	/**< Get heap status */

/*******************************************************************************
 * typedefs                                                                    *
 ******************************************************************************/

/*******************************************************************************
 * globals                                                                     *
 ******************************************************************************/

/*******************************************************************************
 * locals                                                                      *
 ******************************************************************************/

/*******************************************************************************
 * function prototypes                                                         *
 ******************************************************************************/

/**
 * @brief  Initializes the library.
 *
 * @remark  The function automatically gets the heap information,
 *  and mmap to the current user process's virtual address space.
 *
 * @param[out] base_phys  Pointer to store the physical base address of the heap
 * @param[out] size  Pointer to store the size of the heap.
 *  Both base_phys and size can be NULL
 *
 * @return  0 if successful, -errno if failed.
 *
 * @sa  ICMEM_exit()
 */
int ICMEM_init(unsigned long *base_phys, unsigned int *size);

/**
 * @brief  Cleans up the library.
 *
 * @return  0 if successful, -errno if failed.
 *
 * @pre  ICMEM_init() must be called.
 *
 * @sa  ICMEM_init()
 */
int ICMEM_exit(void);

/**
 * @brief  Allocates contiguous buffer.
 *
 * @remark  The align parameter may have no effect when < PAGE_SIZE, because
 *  the cmem driver uses PAGE_SIZE as the default alignment.
 *
 * @param[in] size  Size to allocate
 * @param[in] align  Alignment
 *
 * @return  Allocate buffer pointer (user virtual address) if successful,
 *  NULL if failed.
 *
 * @pre  ICMEM_init() must be called.
 *
 * @sa  ICMEM_free()
 */
void *ICMEM_alloc(unsigned int size, unsigned int align);

/**
 * @brief  Frees an allocated contiguous buffer.
 *
 * @param[in] virt  Buffer pointer to free (user virtual address)
 * @param[in] size  Size of the buffer
 *
 * @return  0 if successful, -errno if failed.
 *
 * @pre  ICMEM_init() must be called.
 *
 * @sa  ICMEM_alloc()
 */
int ICMEM_free(void *virt, unsigned int size);

/**
 * @brief  Gets the physical address of the virtual address.
 *
 * @param[in] virt  Virtual address of the buffer
 *
 * @return  Converted physical address of the buffer.
 *
 * @pre  ICMEM_init() must be called.
 *
 * @sa  ICMEM_getBufferVirtualAddress()
 */
unsigned long ICMEM_getBufferPhysicalAddress(void *virt);

/**
 * @brief  Gets the virtual address of the physical address.
 *
 * @param[in] phys  Physical address of the buffer
 *
 * @return  Converted virtual address of the buffer.
 *
 * @pre  ICMEM_init() must be called.
 *
 * @sa ICMEM_getBufferPhysicalAddress()
 */
void *ICMEM_getBufferVirtualAddress(unsigned long phys);

/**
 * @brief  Gets the icmem heap status.
 *
 * @remark  p_base, v_base, t_size, u_size and u_count can be NULL
 *  if the item is not required.
 *
 * @param[out] p_base  Pointer to store the physical base address
 * @param[out] v_base  Pointer to store the virtual base address
 * @param[out] t_size  Pointer to store the total size
 * @param[out] u_size  Pointer to store the used(allocated) size
 * @param[out] u_count  Pointer to store the used(allocated) count
 *
 * @pre  ICMEM_init() must be called.
 *
 * @return: 0 if successful, -errno if failed.
 */
int
ICMEM_getStat(unsigned long *p_base, unsigned long *v_base,
		unsigned int *t_size, unsigned int *u_size, unsigned int *u_count);

#endif	/* _LIBICMEM_H_ */

