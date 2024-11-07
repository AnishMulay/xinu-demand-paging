#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <paging.h>

int get_bs(bsd_t bs_id, unsigned int npages) {
  /* requests a new mapping of npages with ID map_id */
  STATWORD ps;
  disable(ps);

  if (bs_id > -1 && bs_id < NBS && npages > 0 && npages <= 256)
  {
    if (bsm_tab[bs_id].bs_status == BSM_UNMAPPED)
	  {
		  bsm_tab[bs_id].bs_status = BSM_MAPPED;
		  bsm_tab[bs_id].bs_pid = currpid;
		
		  restore(ps);
		  return npages;		
	  }
	  else
	  {
		  restore(ps);
		  return bsm_tab[bs_id].bs_npages;
	  }
  }
  
  restore(ps);
  return SYSERR;
}


