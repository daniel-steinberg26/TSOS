#ifndef VMM_H
#define VMM_H

#include "utils.h"
#include "pde.h"
#include "pte.h"

void vmmngr_allocat_page(pt_entry* pte);
void vmmngr_free_page(pt_entry* pte);

#endif
