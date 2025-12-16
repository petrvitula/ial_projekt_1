/* ******************************* c206.c *********************************** */
/*  Předmět: Algoritmy (IAL) - FIT VUT v Brně                                 */
/*  Úkol: c206 - Dvousměrně vázaný lineární seznam                            */
/*  Návrh a referenční implementace: Bohuslav Křena, říjen 2001               */
/*  Vytvořil: Martin Tuček, říjen 2004                                        */
/*  Upravil: Kamil Jeřábek, září 2020                                         */
/*           Daniel Dolejška, září 2021                                       */
/*           Daniel Dolejška, září 2022                                       */
/* ************************************************************************** */
/*
** Implementujte abstraktní datový typ dvousměrně vázaný lineární seznam.
** Užitečným obsahem prvku seznamu je hodnota typu int. Seznam bude jako datová
** abstrakce reprezentován proměnnou typu DLList (DL znamená Doubly-Linked
** a slouží pro odlišení jmen konstant, typů a funkcí od jmen u jednosměrně
** vázaného lineárního seznamu). Definici konstant a typů naleznete
** v hlavičkovém souboru c206.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ obousměrně
** vázaný lineární seznam:
**
**      DLL_Init ........... inicializace seznamu před prvním použitím,
**      DLL_Dispose ........ zrušení všech prvků seznamu,
**      DLL_InsertFirst .... vložení prvku na začátek seznamu,
**      DLL_InsertLast ..... vložení prvku na konec seznamu,
**      DLL_First .......... nastavení aktivity na první prvek,
**      DLL_Last ........... nastavení aktivity na poslední prvek,
**      DLL_GetFirst ....... vrací hodnotu prvního prvku,
**      DLL_GetLast ........ vrací hodnotu posledního prvku,
**      DLL_DeleteFirst .... zruší první prvek seznamu,
**      DLL_DeleteLast ..... zruší poslední prvek seznamu,
**      DLL_DeleteAfter .... ruší prvek za aktivním prvkem,
**      DLL_DeleteBefore ... ruší prvek před aktivním prvkem,
**      DLL_InsertAfter .... vloží nový prvek za aktivní prvek seznamu,
**      DLL_InsertBefore ... vloží nový prvek před aktivní prvek seznamu,
**      DLL_GetValue ....... vrací hodnotu aktivního prvku,
**      DLL_SetValue ....... přepíše obsah aktivního prvku novou hodnotou,
**      DLL_Previous ....... posune aktivitu na předchozí prvek seznamu,
**      DLL_Next ........... posune aktivitu na další prvek seznamu,
**      DLL_IsActive ....... zjišťuje aktivitu seznamu.
**
** Při implementaci jednotlivých funkcí nevolejte žádnou z funkcí
** implementovaných v rámci tohoto příkladu, není-li u funkce explicitně
** uvedeno něco jiného.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam
** předá někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**
** Terminologická poznámka: Jazyk C nepoužívá pojem procedura.
** Proto zde používáme pojem funkce i pro operace, které by byly
** v algoritmickém jazyce Pascalovského typu implemenovány jako procedury
** (v jazyce C procedurám odpovídají funkce vracející typ void).
**
**/

/*
*
* Vypracoval: Petr Vitula <xvitulp00@vutbr.cz>
*
*/

#include "c206.h"

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void DLL_Error(void) {
	printf("*ERROR* The program has performed an illegal operation.\n");
	error_flag = true;
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným seznamem,
 * a proto tuto možnost neošetřujte.
 * Vždy předpokládejte, že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu dvousměrně vázaného seznamu
 */
void DLL_Init(DLList *list) {
    // set stuff to NULL
    list->firstElement = NULL;
    list->lastElement = NULL;
    list->activeElement = NULL;
    list->currentLength = 0;
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam do stavu, v jakém se nacházel
 * po inicializaci.
 * Rušené prvky seznamu budou korektně uvolněny voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Dispose(DLList *list) {
    // list was empty, no need to do anything
    if (list == NULL) return;

    DLLElementPtr current = list->firstElement; // set current pointer as first
    DLLElementPtr next; // help pointer for looping

    // loop through list and free elements
    while (current != NULL) {
        next = current->nextElement;
        free(current); 
        current = next; 
    }

    // set list to NULL
    list->firstElement = NULL;
    list->lastElement = NULL;
    list->activeElement = NULL;
    list->currentLength = 0; 
}

/**
 * Vloží nový prvek na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void DLL_InsertFirst(DLList *list, long data) {
    // allocate memory for new elem
    DLLElementPtr newElement = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (newElement == NULL) {
        DLL_Error(); // malloc fail
        return;
    }

    // initialize new elem
    newElement->data = data;
    newElement->previousElement = NULL; 
    newElement->nextElement = list->firstElement; 

    // if list not empty, set current elements previous to our new
    if (list->firstElement != NULL) {
        list->firstElement->previousElement = newElement;
    }

    // set new elem as first
    list->firstElement = newElement;

    // list was empty, set new as also last
    if (list->currentLength == 0) {
        list->lastElement = newElement;
    }

    // increase length
    list->currentLength++;
}

/**
 * Vloží nový prvek na konec seznamu list (symetrická operace k DLL_InsertFirst).
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na konec seznamu
 */
void DLL_InsertLast(DLList *list, long data) {
    // alocate memory for new elem
    DLLElementPtr newElement = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (newElement == NULL) {
        DLL_Error(); // malloc fail
        return;
    }

    // initialize new elem
    newElement->data = data;
    newElement->nextElement = NULL; 
    newElement->previousElement = list->lastElement; 

    // list not emptry, set new elem as the next
    if (list->lastElement != NULL) {
        list->lastElement->nextElement = newElement;
    }

    // set new as the last
    list->lastElement = newElement;

    // if the list was empty, new elem is first
    if (list->currentLength == 0) {
        list->firstElement = newElement;
    }

    // increase length
    list->currentLength++;
}

/**
 * Nastaví první prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_First(DLList *list) {
    list->activeElement = list->firstElement; // set the first element as active
}

/**
 * Nastaví poslední prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Last(DLList *list) {
    list->activeElement = list->lastElement; // set the last element as active
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetFirst(DLList *list, long *dataPtr) {
    // if empty, return
    if (list->firstElement == NULL) {
        DLL_Error(); 
        return;
    }

    // load the value to the dataPtr
    *dataPtr = list->firstElement->data;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu posledního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetLast(DLList *list, long *dataPtr) {
    // Zkontroluj, zda je seznam prázdný (nemá žádný poslední prvek)
    if (list->lastElement == NULL) {
        DLL_Error(); // Pokud je seznam prázdný, zavolej DLL_Error()
        return;
    }

    // Ulož hodnotu posledního prvku do proměnné, na kterou ukazuje dataPtr
    *dataPtr = list->lastElement->data;
}

/**
 * Zruší první prvek seznamu list.
 * Pokud byl první prvek aktivní, aktivita se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteFirst(DLList *list) {
    // Pokud je seznam prázdný, nic nedělej
    if (list->firstElement == NULL) {
        return;
    }

    // if first is active, remove his activity
    if (list->activeElement == list->firstElement) {
        list->activeElement = NULL;
    }

    // keep pointer for safe deletion
    DLLElementPtr elementToDelete = list->firstElement;

    // update first element
    if (list->firstElement->nextElement != NULL) {
        list->firstElement = list->firstElement->nextElement;
        list->firstElement->previousElement = NULL; // new element does not have previous element
    } else {
        // if only element, the list deleted
        list->firstElement = NULL;
        list->lastElement = NULL;
    }

    // free
    free(elementToDelete);

    // decrease length
    list->currentLength--;
}

/**
 * Zruší poslední prvek seznamu list.
 * Pokud byl poslední prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteLast(DLList *list) {
    // not active, return
    if (list->lastElement == NULL) {
        return;
    }

    // if last was active, remove activeness
    if (list->activeElement == list->lastElement) {
        list->activeElement = NULL;
    }

    // keep pointer for safe deletion
    DLLElementPtr elementToDelete = list->lastElement;

    // update the last
    if (list->lastElement->previousElement != NULL) {
        list->lastElement = list->lastElement->previousElement;
        list->lastElement->nextElement = NULL; // new last element is last
    } else {
        // only one element, delete list
        list->firstElement = NULL;
        list->lastElement = NULL;
    }

    // free
    free(elementToDelete);

    // decrease length
    list->currentLength--;
}

/**
 * Zruší prvek seznamu list za aktivním prvkem.
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * posledním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteAfter(DLList *list) {
    // not active, return
    if (list->activeElement == NULL || list->activeElement->nextElement == NULL) {
        return;
    }

    // keep pointer for the safe deletion
    DLLElementPtr elementToDelete = list->activeElement->nextElement;

    // if element after active exist
    if (elementToDelete->nextElement != NULL) {
        elementToDelete->nextElement->previousElement = list->activeElement;
    } else {
        // update last element if after last and active
        list->lastElement = list->activeElement;
    }

    // adjust pointer of the next
    list->activeElement->nextElement = elementToDelete->nextElement;

    // free
    free(elementToDelete);

    // decrease length
    list->currentLength--;
}

/**
 * Zruší prvek před aktivním prvkem seznamu list .
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * prvním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteBefore(DLList *list) {
    // Pokud není seznam aktivní nebo je aktivní prvek první, nedělej nic
    if (list->activeElement == NULL || list->activeElement->previousElement == NULL) {
        return;
    }

    // temporarily store the element to be removed
    DLLElementPtr elementToDelete = list->activeElement->previousElement;

    // update pointer of the before
    if (elementToDelete->previousElement != NULL) {
        elementToDelete->previousElement->nextElement = list->activeElement;
    } else {
        // update first element
        list->firstElement = list->activeElement;
    }

    // adjust the pointers of active
    list->activeElement->previousElement = elementToDelete->previousElement;

    // free
    free(elementToDelete);

    // decrease length
    list->currentLength--;
}

/**
 * Vloží prvek za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void DLL_InsertAfter(DLList *list, long data) {
    // not active list, return
    if (list->activeElement == NULL) {
        return;
    }

    // Alokace nového prvku
    DLLElementPtr newElement = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (newElement == NULL) {
        DLL_Error();  // malloc failure
        return;
    }

    // set data 
    newElement->data = data;

    // connect new with after active
    newElement->nextElement = list->activeElement->nextElement;
    if (newElement->nextElement != NULL) {
        newElement->nextElement->previousElement = newElement;
    } else {
        // if last, update
        list->lastElement = newElement;
    }

    // connect new with active
    list->activeElement->nextElement = newElement;
    newElement->previousElement = list->activeElement;

    // increase length
    list->currentLength++;
}

/**
 * Vloží prvek před aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu před právě aktivní prvek
 */
void DLL_InsertBefore(DLList *list, long data) {
    // not active, return
    if (list->activeElement == NULL) {
        return;
    }

    // Alokace nového prvku
    DLLElementPtr newElement = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (newElement == NULL) {
        DLL_Error();  /// memory allocation failed
        return;
    }

    // set the value of the new element
    newElement->data = data;

    // link the new element to the previous one
    newElement->previousElement = list->activeElement->previousElement;
    if (newElement->previousElement != NULL) {
        newElement->previousElement->nextElement = newElement;
    } else {
        // if the active element was the first
        list->firstElement = newElement;
    }

    // connect new with active
    newElement->nextElement = list->activeElement;
    list->activeElement->previousElement = newElement;

    // Zvětšení délky seznamu
    list->currentLength++;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, volá funkci DLL_Error ().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetValue(DLList *list, long *dataPtr) {
    // list is not active
    if (list->activeElement == NULL) {
        DLL_Error();
        return;
    }

    // return the value of the active element
    *dataPtr = list->activeElement->data;
}

/**
 * Přepíše obsah aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, nedělá nic.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void DLL_SetValue(DLList *list, long data) {
    // not active list, return
    if (list->activeElement == NULL) {
        return;
    }

    // set the new value of the active element
    list->activeElement->data = data;
}

/**
 * Posune aktivitu na následující prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na posledním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Next(DLList *list) {
    // not active list, return
    if (list->activeElement == NULL) {
        return;
    }

    // Pokud je aktivní prvek poslední, seznam se stane neaktivním
    if (list->activeElement->nextElement == NULL) {
        list->activeElement = NULL; // list is not active
    } else {
        // move activity to the next element
        list->activeElement = list->activeElement->nextElement;
    }
}


/**
 * Posune aktivitu na předchozí prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na prvním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Previous(DLList *list) {
    // not acitve list, return
    if (list->activeElement == NULL) {
        return;
    }

    // Pokud je aktivní prvek první, seznam se stane neaktivním
    if (list->activeElement->previousElement == NULL) {
        list->activeElement = NULL; // list is not active
    } else {
        // move activity to the previous element
        list->activeElement = list->activeElement->previousElement;
    }
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 *
 * @returns Nenulovou hodnotu v případě aktivity prvku seznamu, jinak nulu
 */
bool DLL_IsActive(DLList *list) {
    // check if the list is active
    return list->activeElement != NULL;
}

/* Konec c206.c */
