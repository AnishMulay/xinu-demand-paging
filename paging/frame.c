/* frame.c - manage physical frames */
#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <paging.h>

/*-------------------------------------------------------------------------
 * init_frm - initialize frm_tab
 *-------------------------------------------------------------------------
 */
SYSCALL init_frm()
{
  STATWORD 	ps;
	disable(ps);
	
	int i = 0;
	for (i = 0; i < NFRAMES; i++)
	{
		frm_tab[i].fr_status = FRM_UNMAPPED;
		frm_tab[i].fr_pid = -1;
		frm_tab[i].fr_vpno = 0;
		frm_tab[i].fr_refcnt = 0;
		frm_tab[i].fr_type = FR_PAGE;
		frm_tab[i].fr_dirty = 0;
		frm_tab[i].next_fr = -1;		
	}

	restore(ps);
  return OK;
}

/*-------------------------------------------------------------------------
 * get_frm - get a free frame according page replacement policy
 *-------------------------------------------------------------------------
 */
SYSCALL get_frm(int* avail)
{
  STATWORD 	ps;
	disable(ps);
	
	int i = 0;
	for (i = 0; i < NFRAMES; i++)
	{
		if (frm_tab[i].fr_status == FRM_UNMAPPED) /* 1st unmapped frame  */
		{
			*avail = i;	
			restore(ps);
			return OK;
		}				
	}

  /*Handle case where all frames are mapped*/
  restore(ps);
  return OK;
}

/*-------------------------------------------------------------------------
 * free_frm - free a frame 
 *-------------------------------------------------------------------------
 */
SYSCALL free_frm(int i)
{

  kprintf("FREE FRAME To be implemented!\n");
  return OK;
}

// int sc_policy() {
// 	STATWORD ps;
// 	disable(ps);

// 	int current_frame = proctab[currpid].frame_list_current;
// 	int previous_frame = -1;
// 	unsigned long pdbr = proctab[currpid].pdbr;

// 	while(current_frame != -1) {
// 		fr_map_t* frame = &frm_tab[current_frame];
		
// 		int vpno = frame.fr_vpno;
// 		int ptno = vpno/1024;
// 		int pgno = vpno%1024;
// 		pd_t* pde = (pd_t*) (pdbr + ptno*sizeof(pd_t));
// 		pt_t* pte = (pt_t*) (pde->pd_base*4096 + pgno*sizeof(pt_t));

// 		if(pte->pt_acc == 0) {
// 			if(current_frame == proctab[currpid].frame_list_head) {
// 				proctab[currpid].frame_list_head = &frm_tab[current_frame].next_fr;
// 				proctab[currpid].frame_list_current = &frm_tab[current_frame].next_fr;
// 				frm_tab[current_frame].next_fr = -1;
// 				restore(ps);
// 				return current_frame;
// 			}
// 			else {
// 				frm_tab[previous_frame].next_fr = frm_tab[current_frame];
// 				frm_tab[current_frame]->next_fr = -1;
// 				restore(ps);
// 				return current_frame;
// 			}
// 		}
// 		else {
// 			pte->pr_acc = 0;
// 			previous_frame = current_frame;
// 			current_frame = frm_tab[current_frame].next_fr;
// 		}
// 	}

// 	frm_tab[current_frame].next_fr = -1;
// 	restore(ps);
// 	return current_frame;
// }



