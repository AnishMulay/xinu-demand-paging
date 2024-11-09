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
			if(proctab[currpid].frame_list_head == -1) {
				// kprintf("HEAD MIL GAYA BHAI HEAD MIL GAYA....... %d\n", i);
				proctab[currpid].frame_list_head = i;
				frm_tab[i].next_fr = i;
			}
			else {
				// kprintf("CHALO CHALO SAB LINE ME LAGO EK EK KARKE CHALO ...... %d\n", i);
				int temp = frm_tab[proctab[currpid].frame_list_head].next_fr;
				frm_tab[proctab[currpid].frame_list_head].next_fr = i;
				frm_tab[i].next_fr = temp;
			}
			// kprintf("unmapped frm found %d\n", i);
			restore(ps);
			return OK;
		}				
	}

	int frame_id;
	frame_id = sc_policy();

	// kprintf("need to free frm %d\n", frame_id);

	if (frame_id > -1 && frame_id < NFRAMES)
	{
		free_frm(frame_id);
		*avail = frame_id;	
		if(proctab[currpid].frame_list_head == -1) {
			proctab[currpid].frame_list_head = frame_id;
			frm_tab[frame_id].next_fr = frame_id;
		}
		else {
			int temp = frm_tab[proctab[currpid].frame_list_head].next_fr;
			frm_tab[proctab[currpid].frame_list_head].next_fr = frame_id;
			frm_tab[frame_id].next_fr = temp;
		}
		restore(ps);
		return(OK);
	}	
		
  restore(ps);
  return SYSERR;
}

/*-------------------------------------------------------------------------
 * free_frm - free a frame 
 *-------------------------------------------------------------------------
 */
SYSCALL free_frm(int i)
{
	unsigned int a = frm_tab[i].fr_vpno*NBPG;
	int store, pageth;
	if(bsm_lookup(currpid, a, &store, &pageth) == SYSERR) {
		kill(currpid);
		return SYSERR;
	}

	unsigned long pdbr = proctab[currpid].pdbr;
	int ptno = frm_tab[i].fr_vpno/1024;
	int pgno = frm_tab[i].fr_vpno%1024;
	pd_t* pde = (pd_t*) (pdbr + ptno*sizeof(pd_t));
	pt_t* pte = (pt_t*) (pde->pd_base*4096 + pgno*sizeof(pt_t));

	write_bs((char*)((FRAME0 + i) * NBPG), store, pageth);

	frm_tab[i].fr_status = FRM_UNMAPPED;
	frm_tab[i].fr_pid = -1;
	frm_tab[i].fr_vpno = -1;
	frm_tab[i].fr_dirty = 0;
	frm_tab[i].next_fr = -1;
	frm_tab[pde->pd_base - FRAME0].fr_refcnt--;
	return OK;
}

int sc_policy() {
	// kprintf("SC_POLICY CALLED HAHAHHAHAHAHHAHHAHAHHAHAH\n");
	STATWORD ps;
	disable(ps);

	int current_frame = proctab[currpid].frame_list_head;
	int previous_frame = -1;
	unsigned long pdbr = proctab[currpid].pdbr;

	while(current_frame != -1) {
		// kprintf("SC_POLICY CALLED. Checking frame: %d\n", current_frame);
		// sleep(1);
		fr_map_t* frame = &frm_tab[current_frame];
		
		int vpno = frame->fr_vpno;
		int ptno = vpno/1024;
		int pgno = vpno%1024;
		pd_t* pde = (pd_t*) (pdbr + ptno*sizeof(pd_t));
		pt_t* pte = (pt_t*) (pde->pd_base*4096 + pgno*sizeof(pt_t));

		if(pte->pt_acc == 0) {
			if(previous_frame == -1) {
				proctab[currpid].frame_list_head = frm_tab[current_frame].next_fr;
				frm_tab[current_frame].next_fr = -1;
				restore(ps);
				return current_frame;
			}
			else {
				frm_tab[previous_frame].next_fr = frm_tab[current_frame].next_fr;
				proctab[currpid].frame_list_head = frm_tab[current_frame].next_fr;
				frm_tab[current_frame].next_fr = -1;
				restore(ps);
				return current_frame;
			}
		}
		else {
			// if(frm_tab[current_frame].next_fr < 0 || frm_tab[current_frame].next_fr >= NFRAMES)
			// {
			// 	kprintf("Kuch toh CRAZY ho gaya %d\n", frm_tab[current_frame].next_fr);
			// 	sleep(10);
			// }

			pte->pt_acc = 0;
			previous_frame = current_frame;
			current_frame = frm_tab[current_frame].next_fr;
			
		}
	}
	// kprintf("Frame %d it is.\n", current_frame);
	frm_tab[current_frame].next_fr = -1;
	restore(ps);
	return current_frame;
}



