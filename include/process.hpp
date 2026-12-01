#pragma once

#include "memory_management.hpp"
#include <interrupt_descriptor_table.hpp>
#include <types.hpp>

// --- IMPLEMENTED CLASSES ---
class MemoryManager;
class Process;
class ProcessusManager;

// --- IMPLEMENTED TYPES ---
typedef void(*func_process)(Process* own_addr);

// --- ASM FUNCTIONS ---
extern "C" void switch_context(uint32_t* current_esp_ptr, uint32_t next_esp); // check switch_context.asm

// --- STACKFRAME ---
// !! Généré par IA
struct StackFrame {
    // Les dépilés par popad (dans l'ordre inverse du pushad)
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t esp_dummy; // Ignoré par popad, mais prend de la place
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;
    
    // Le registre dépilé par popfd
    uint32_t eflags;
    
    // L'adresse de retour dépilée par ret
    uint32_t eip;
} __attribute__((packed));


// --- PROCESS ---
enum ProcessState {READY, RUNNING, BLOCKED, TERMINATED};

class Process {

    friend class ProcessusManager;

	public:
		~Process();

        void init(func_process f, uint16_t pid);

        uint16_t get_pid();

        bool terminate();

    protected:
        uint16_t pid;           // Identifiant unique du processus
        ProcessState state;     // Etat actuel

	private:
		uint32_t stack_size;          // en octet
		uint32_t esp;                 // ESP sauvegardé
        // !! DOIT ABSOLUMENT SE TROUVER A LA FIN DE LA STRUCTURE MEMOIRE
		uint8_t stack[4096];          // Pile Kernel du processus

};

struct ProcessNode {
    Process process;
    ProcessNode* next;
    ProcessNode* prev;
};


class ProcessusManager {
    public:

        static ProcessusManager& Instance();
    
        uint32_t AddProcess(func_process p, int64_t stack_min_size=4096); // return pid
        void Schedule();
    
    protected:
        ProcessusManager();
        
    private:
        MemoryManager& memory_manager;

        static ProcessusManager* _instance_address;
    
        ProcessNode* process_table;
        uint16_t last_pid;
        
};