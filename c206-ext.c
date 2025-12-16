/*
 *  Předmět: Algoritmy (IAL) - FIT VUT v Brně
 *  Rozšíření pro příklad c206.c (Dvousměrně vázaný lineární seznam)
 *  Vytvořil: Daniel Dolejška, září 2024
 */

/*
*
*   Vypracoval: Petr Vitula <xvitulp00@vutbr.cz>
*
*/

#include "c206-ext.h"

bool error_flag;
bool solved;

/**
 * Tato metoda simuluje příjem síťových paketů s určenou úrovní priority.
 * Přijaté pakety jsou zařazeny do odpovídajících front dle jejich priorit.
 * "Fronty" jsou v tomto cvičení reprezentovány dvousměrně vázanými seznamy
 * - ty totiž umožňují snazší úpravy pro již zařazené položky.
 * 
 * Parametr `packetLists` obsahuje jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Pokud fronta s odpovídající prioritou neexistuje, tato metoda ji alokuje
 * a inicializuje. Za jejich korektní uvolnení odpovídá volající.
 * 
 * V případě, že by po zařazení paketu do seznamu počet prvků v cílovém seznamu
 * překročil stanovený MAX_PACKET_COUNT, dojde nejdříve k promazání položek seznamu.
 * V takovémto případě bude každá druhá položka ze seznamu zahozena nehledě
 * na její vlastní prioritu ovšem v pořadí přijetí.
 * 
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param packet Ukazatel na strukturu přijatého paketu
 */

void receive_packet(DLList *packetLists, PacketPtr packet) {
    // if we get invalid parameters, return immediately
    if (packet == NULL || packetLists == NULL) {
        return;
    }

    // find the queue for the given priority
    QosPacketListPtr priorityList = NULL;
    DLL_First(packetLists);
    
    // loop through queues, if we already have one for the same prio
    while (DLL_IsActive(packetLists)) {
        QosPacketListPtr currentList;
        DLL_GetValue(packetLists, (long *)&currentList);
        
        // if we find a queue with the same priority, we add the packet to it
        if (currentList->priority == packet->priority) {
            priorityList = currentList; // save the current queue
            
            // check the number of packets and remove every second one if the limit is exceeded
            int packetCount = 0; // number of current packets
            DLL_First(priorityList->list);
            while (DLL_IsActive(priorityList->list)) {
                packetCount++;
                DLL_Next(priorityList->list);
            }

            // removing packets when exceeding MAX_PACKET_COUNT
            if (packetCount >= MAX_PACKET_COUNT) {
                int count = 0;
                DLL_First(priorityList->list);
                while (count < packetCount && DLL_IsActive(priorityList->list)) {
                    DLL_DeleteAfter(priorityList->list);
                    count++;
                    DLL_Next(priorityList->list);
                }
            }

            // add the packet to the queue
            DLL_InsertLast(priorityList->list, (long)packet);
            return; // end the function because the packet has been successfully added
        }
        
        DLL_Next(packetLists);
    }

    // if a queue for the given priority does not exist, we create it
    if (priorityList == NULL) {
        priorityList = (QosPacketListPtr)malloc(sizeof(QosPacketList));
        if (priorityList == NULL) {
            return; // allocation failed
        }
        
        priorityList->priority = packet->priority;
        priorityList->list = (DLList *)malloc(sizeof(DLList));
        if (priorityList->list == NULL) {
            free(priorityList);
            return; // allocation failed
        }

        // initialize a new queue of packets
        DLL_Init(priorityList->list);

        // insert the new queue in the correct position by priority (descending)
        DLL_First(packetLists);
        int inserted = 0;

        // go through the priority list and insert the queue in the correct place
        while (DLL_IsActive(packetLists)) {
            QosPacketListPtr existingList;
            DLL_GetValue(packetLists, (long *)&existingList);

            // if we find a queue with a lower priority, we insert it before it
            if (existingList->priority < priorityList->priority) {
                DLL_InsertBefore(packetLists, (long)priorityList);
                inserted = 1;
                break;
            }

            DLL_Next(packetLists);
        }

        // if we did not insert the queue before another, we add it to the end
        if (!inserted) {
            DLL_InsertLast(packetLists, (long)priorityList);
        }
    }

    // add the packet to the newly created queue
    DLL_InsertLast(priorityList->list, (long)packet);
}



/**
 * Tato metoda simuluje výběr síťových paketů k odeslání. Výběr respektuje
 * relativní priority paketů mezi sebou, kde pakety s nejvyšší prioritou
 * jsou vždy odeslány nejdříve. Odesílání dále respektuje pořadí, ve kterém
 * byly pakety přijaty metodou `receive_packet`.
 * 
 * Odeslané pakety jsou ze zdrojového seznamu při odeslání odstraněny.
 * 
 * Parametr `packetLists` obsahuje ukazatele na jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Parametr `outputPacketList` obsahuje ukazatele na odeslané pakety (`PacketPtr`).
 * 
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param outputPacketList Ukazatel na seznam paketů k odeslání
 * @param maxPacketCount Maximální počet paketů k odeslání
 */

void send_packets(DLList *packetLists, DLList *outputPacketList, int packetCount) {
    // check invalid parameters
    if (packetLists == NULL || outputPacketList == NULL || packetCount <= 0) {
        return; 
    }

    // variables for tracking the number of sent packets
    int sentCount = 0;

    // traversing the list of priority queues
    DLL_First(packetLists);
    while (DLL_IsActive(packetLists) && sentCount < packetCount) {
        QosPacketListPtr currentList;
        DLL_GetValue(packetLists, (long *)&currentList);

        // sending packets in the current priority queue
        DLL_First(currentList->list);
        while (DLL_IsActive(currentList->list) && sentCount < packetCount) {
            PacketPtr packet;
            DLL_GetValue(currentList->list, (long *)&packet);

            // add the packet to the output list
            DLL_InsertLast(outputPacketList, (long)packet);
            sentCount++;

            // save the pointer to the next packet and before removing, we move to the next element
            DLL_Next(currentList->list); 

            // remove the current packet from the list
            DLL_DeleteFirst(currentList->list);
        }

        // move to the next priority
        DLL_Next(packetLists);
    }
}