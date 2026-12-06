/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_MEMORY_DELEGATION_H
#define _LINUX_MEMORY_DELEGATION_H

#include <linux/types.h>
#include <linux/mm_types.h>
#include <linux/errno.h>
#include <uapi/linux/memory_delegation.h>

struct task_struct;
struct vm_fault;

#ifdef CONFIG_MEMORY_DELEGATION
bool memory_delegation_retained_vma(const struct vm_area_struct *vma);
bool memory_delegation_is_retained_pte(const struct vm_area_struct *vma, u64 value);
bool memory_delegation_access_allowed(const struct vm_area_struct *vma, unsigned long address);
vm_fault_t memory_delegation_protnone_fault(struct vm_fault *vmf);
int memory_delegation_arena_register(unsigned int cpu, unsigned int nr_pages,
				     unsigned int owner_slots);
void memory_delegation_arena_unregister(unsigned int cpu);

/* F_SHARED_RINGS: ring_addr points to md_shared_registration, not a v1 ring. */
int memory_delegation_register_ring(unsigned int cpu, unsigned long arena_base,
				    unsigned long ring_addr,
				    unsigned long flags);

int memory_delegation_submit_log(unsigned int cpu, unsigned long arena_base,
				 const struct md_shadow_log *log,
				 unsigned int nr_entries);

void memory_delegation_on_context_switch(struct task_struct *prev,
					 struct task_struct *next);
int memory_delegation_fork_mm(struct task_struct *task, struct mm_struct *new_mm,
			      struct mm_struct *old_mm);
void memory_delegation_mm_release(struct mm_struct *mm);

/*
 * Runs in process context with mmap_write_lock(mm) held.
 * Scans chunk generations and revokes stale mappings via unmap.
 */
int memory_delegation_sync_mm(struct mm_struct *mm, unsigned int cpu,
			      unsigned long arena_base);

#else
static inline bool memory_delegation_retained_vma(const struct vm_area_struct *vma) { return false; }
static inline bool memory_delegation_is_retained_pte(const struct vm_area_struct *vma, u64 value) { return false; }
static inline bool memory_delegation_access_allowed(const struct vm_area_struct *vma, unsigned long address) { return true; }
static inline vm_fault_t memory_delegation_protnone_fault(struct vm_fault *vmf) { return VM_FAULT_FALLBACK; }
static inline int memory_delegation_arena_register(unsigned int cpu,
						   unsigned int nr_pages,
						   unsigned int owner_slots)
{
	return -EOPNOTSUPP;
}

static inline void memory_delegation_arena_unregister(unsigned int cpu)
{
}

static inline int memory_delegation_register_ring(unsigned int cpu,
						  unsigned long arena_base,
						  unsigned long ring_addr,
						  unsigned long flags)
{
	return -EOPNOTSUPP;
}

static inline int memory_delegation_submit_log(unsigned int cpu,
					       unsigned long arena_base,
					       const struct md_shadow_log *log,
					       unsigned int nr_entries)
{
	return -EOPNOTSUPP;
}

static inline void memory_delegation_on_context_switch(struct task_struct *prev,
						       struct task_struct *next)
{
}

static inline int memory_delegation_fork_mm(struct task_struct *task,
					    struct mm_struct *new_mm,
					    struct mm_struct *old_mm)
{
	return 0;
}

static inline void memory_delegation_mm_release(struct mm_struct *mm)
{
}

static inline int memory_delegation_sync_mm(struct mm_struct *mm,
					    unsigned int cpu,
					    unsigned long arena_base)
{
	return -EOPNOTSUPP;
}

#endif

#endif /* _LINUX_MEMORY_DELEGATION_H */
