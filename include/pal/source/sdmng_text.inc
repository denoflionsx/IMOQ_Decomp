#line 2 "include/source/sdmng_text.inc"
// Memory card messages; lines are NUL-separated

// NUL-separated lines
static char* saveSysMsgNOCARD1 = "Memory card (8MB) (for\0PlayStation%E2) is not inserted\0in MEMORY CARD slot 1.\0\0";
static char* saveSysMsgNOCARD2 = "Memory card (8MB) (for\0PlayStation%E2) is not inserted\0in MEMORY CARD slot 2.\0\0";
static char* saveSysMsgTYPE = "This is not a memory card (8MB)\0(for PlayStation%E2).\0\0\0";
static char* saveSysMsgTYPE_1 = "No memory card (8MB) (for\0PlayStation%E2) inserted in\0MEMORY CARD slot 1.\0\0";
static char* saveSysMsgTYPE_2 = "No memory card (8MB) (for\0PlayStation%E2) inserted in\0MEMORY CARD slot 2.\0\0";
static char* saveSysMsgMEMFULL = "There is not enough free space on\0this memory card (8MB) (for\0PlayStation%E2).\0\0";
static char* saveSysMsgMEMFULL_1 = "There is not enough free space on\0the memory card (8MB) (for\0PlayStation%E2) in MEMORY CARD slot 1.\0\0";
static char* saveSysMsgMEMFULL_2 = "There is not enough free space on\0the memory card (8MB) (for\0PlayStation%E2) in MEMORY CARD slot 2.\0\0";
static char* saveSysMsgMEMFULL2 = "To save this game, at least\0" "709 KB is needed.\0\0\0";
static char* saveSysMsgNOFORMAT = "This memory card (8MB) (for\0PlayStation%E2) is not formatted.\0\0\0";
static char* saveSysMsgNOFORMAT_1 = "The memory card (8MB) (for\0PlayStation%E2) in MEMORY\0CARD slot 1 is not formatted.\0\0";
static char* saveSysMsgNOFORMAT_2 = "The memory card (8MB) (for\0PlayStation%E2) in MEMORY\0CARD slot 2 is not formatted.\0\0";
static char* saveSysMsgNOFORMAT2 = "Format this memory card (8MB)\0(for PlayStation%E2)?\0\0\0";
static char* saveSysMsgSLOTSEL = "Select MEMORY CARD slot. \0\0\0\0";
static char* saveSysMsgLOADSEL = "Select data to load.\0\0\0\0";
static char* saveSysMsgLOAD = "Load this data?\0\0\0\0";
static char* saveSysMsgLOADING1 =
    "Loading....  Do not remove memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 1, controller or\0reset/switch off console.\0";
static char* saveSysMsgLOADING2 =
    "Loading....  Do not remove memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 2, controller or\0reset/switch off console.\0";
static char* saveSysMsgLOADEND = "Data loaded.\0\0\0\0";
static char* saveSysMsgLOADERR = "Load failed.\0\0\0\0";
static char* saveSysMsgLOADERR_1 = "Load failed! Check memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 1,\0and please try again.\0";
static char* saveSysMsgLOADERR_2 = "Load failed! Check memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 2,\0and please try again.\0";
static char* saveSysMsgSAVESEL = "Select a place to save.\0\0\0\0";
static char* saveSysMsgSAVE1 =
    "Saving....  Do not remove memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 1, controller or\0reset/switch off console.\0";
static char* saveSysMsgSAVE2 =
    "Saving....  Do not remove memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 2, controller or\0reset/switch off console.\0";
static char* saveSysMsgSAVEEND = "Data saved.\0\0\0\0";
static char* saveSysMsgSAVEERR = "Save failed.\0\0\0\0";
static char* saveSysMsgNEWWRITE = "Create new data?\0\0\0\0";
static char* saveSysMsgOVERWRITE = "Data already exists.\0Overwrite data?\0\0\0";
static char* saveSysMsgFORMAT1 =
    "Formatting....  Do not remove memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 1, controller or\0reset/switch off console.\0";
static char* saveSysMsgFORMAT2 =
    "Formatting....  Do not remove memory\0card (8MB) (for PlayStation%E2) in\0MEMORY CARD slot 2, controller or\0reset/switch off console.\0";
static char* saveSysMsgFORMATEND = "Formatted memory card (8MB)\0(for PlayStation%E2).\0\0\0";
static char* saveSysMsgFORMATERR = "Format failed.\0\0\0\0";
static char* saveSysMsgMKDIR1 =
    "Creating save data.  Do not remove\0memory card (8MB) (for PlayStation%E2)\0in MEMORY CARD slot 1, controller\0"
    "or reset/switch off console.\0";
static char* saveSysMsgMKDIR2 =
    "Creating save data.  Do not remove\0memory card (8MB) (for PlayStation%E2)\0in MEMORY CARD slot 2, controller\0"
    "or reset/switch off console.\0";
static char* saveSysMsgMKDIREND = "Save data created.\0\0\0\0";
static char* saveSysMsgMKDIRERR = "Data creation failed.\0\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_10 =
    "Data about to be overwritten is\0#R.hack//INFECTION Clear Data#W.\0This is required to transfer data\0to the next volume.\0";
static char* saveSysMsgClrDataOVERWRITE_11 = "Saving will result in loss of\0#R.hack//INFECTION Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgClrDataOVERWRITE_20 =
    "Data about to be overwritten is\0#R.hack//MUTATION Clear Data#W.\0This is required to transfer data\0to the next volume.\0";
static char* saveSysMsgClrDataOVERWRITE_21 = "Saving will result in loss of\0#R.hack//MUTATION Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgClrDataOVERWRITE_30 =
    "Data about to be overwritten is\0#R.hack//OUTBREAK Clear Data#W.\0This is required to transfer data\0to the next volume.\0";
static char* saveSysMsgClrDataOVERWRITE_31 = "Saving will result in loss of\0#R.hack//OUTBREAK Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgClrDataOVERWRITE_40 = "Data about to be overwritten is\0#R.hack//QUARANTINE Clear Data#W.\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_41 = "Saving will result in loss of\0#R.hack//QUARANTINE Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgNODIR = "There is no saved data for this\0game. Create new save data?\0\0\0";
static char* saveSysMsgNODIR_10 = "There is no saved data for\0.hack//INFECTION (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_11 = "Create new save data for\0.hack//INFECTION?\0\0\0";
static char* saveSysMsgNODIR_20 = "There is no saved data for\0.hack//MUTATION (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_21 = "Create new save data for\0.hack//MUTATION?\0\0\0";
static char* saveSysMsgNODIR_30 = "There is no saved data for\0.hack//OUTBREAK. (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_31 = "Create new save data for\0.hack//OUTBREAK?\0\0\0";
static char* saveSysMsgNODIR_40 = "There is no saved data for\0.hack//QUARANTINE (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_41 = "Create new save data for\0.hack//QUARANTINE?\0\0\0";
static char* saveSysMsgNODIR_10_LD = "There is no .hack//INFECTION\0saved data.\0\0\0";
static char* saveSysMsgNODIR_20_LD = "There is no .hack//MUTATION\0saved data.\0\0\0";
static char* saveSysMsgNODIR_30_LD = "There is no .hack//OUTBREAK\0saved data.\0\0\0";
static char* saveSysMsgNODIR_40_LD = "There is no .hack//QUARANTINE\0saved data.\0\0\0";
static char* saveSysMsgDATA_BRK = "Data is corrupted.\0\0\0\0";
static char* saveSysMsgNOCARD_Boot =
    "Memory card (8MB) (for PlayStation%E2) is not\0inserted. At least 709 KB is needed to\0save this game.\0Start the game anyway?\0";
static char* saveSysMsgMEMFULL_Boot =
    "Insufficient free space on memory card (8MB) (for\0PlayStation%E2) in MEMORY CARD slot 1 or MEMORY CARD\0"
    "slot 2. Insert a memory card (8MB) (for PlayStation%E2)\0with at least 709 KB of free space, or create some space\0"
    "using the console's internal browser. Start the game anyway?\0";
char* saveSysMsgMEMFULL_Boot2 = "\0\0\0";
static char* saveSysMsgMEMFULL_Boot_1 =
    "There is insufficient free space on memory card\0(8MB) (for PlayStation%E 2) in MEMORY CARD slot 1.\0"
    "At least 709 KB is needed to save this game.\0Start the game anyway?\0";
static char* saveSysMsgMEMFULL_Boot_2 =
    "There is insufficient free space on memory card\0(8MB) (for PlayStation%E2) in MEMORY CARD slot 2.\0"
    "At least 709 KB is needed to save this game.\0Start the game anyway?\0";

// The texts that name the slot
static char* saveSysMsgSlot[4][2] = {
    { saveSysMsgNOFORMAT_1, saveSysMsgNOFORMAT_2 },
    { saveSysMsgMEMFULL_1, saveSysMsgMEMFULL_2 },
    { saveSysMsgTYPE_1, saveSysMsgTYPE_2 },
    { saveSysMsgLOADERR_1, saveSysMsgLOADERR_2 },
};
