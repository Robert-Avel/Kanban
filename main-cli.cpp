#include "MasterFrame.hpp"
#include <string>
#include <CerealShell/CerealShell.hpp>
#include "cli-interface/cli-wrapper.hpp"

std::string translateStatus(kb::Status s) {
    switch (s) {
    case kb::SET_OFF:
        return "Mark set to OFF";
    case kb::SET_ON:
        return "Mark set to ON";
    case kb::SUCCESS:
        return "Sucess Operation";
    case kb::FAIL:
        return "Fatal fail";
    case kb::TASK_NOT_FOUND:
        return "Sub Task not Found";
    case kb::SUPER_TASK_NOT_FOUND:
        return "Super Task not Found";
    case kb::FRAME_NOT_FOUND:
        return "Frame not Found";
    case kb::DUPLICATED:
        return "The value already exist (Duplicated)";
    case kb::INCOMPLETE_MARK:
        return "You must mark all Sub Tasks/Super Tasks";
    default:
        return "NULL";
    }
}

static kb::Kanban kaba(".local/share/");

CPP_FUNCTION_NEW(KBnewTask, KanbanCLI::newTask, STRING, 4, (kaba, c0, c1, c2, c3),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(2, STRING)
	CPP_ARG_ASSEMBLY_POS(3, STRING)
)


CPP_FUNCTION_NEW(KBnewSuperTask, KanbanCLI::newSuperTask, STRING, 3, (kaba, c0, c1, c2),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, STRING)
	CPP_ARG_ASSEMBLY_POS(2, STRING)
)

CPP_FUNCTION_NEW(KBnewFrame, KanbanCLI::newFrame, STRING, 1, (kaba, c0),
	CPP_ARG_ASSEMBLY_POS(0, STRING)
)


CPP_FUNCTION_NEW(KBdeleteTask, KanbanCLI::deleteTask, STRING, 3, (kaba, c0, c1, c2, cforce),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(2, UNSIGNED_LONG)
	CPP_ARG_FLAG(force)

)

CPP_FUNCTION_NEW(KBdeleteSuperTask, KanbanCLI::deleteSuperTask, STRING, 2, (kaba, c0, c1, cforce),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_FLAG(force)
)

CPP_FUNCTION_NEW(KBdeleteFrame, KanbanCLI::deleteFrame, STRING, 1, (kaba, c0, cforce),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_FLAG(force)
)

CPP_FUNCTION_NEW(KBgetTask, KanbanCLI::getTask, STRING, 3, (kaba, c0, c1, c2),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(2, UNSIGNED_LONG)
)

CPP_FUNCTION_NEW(KBgetSuperTask, KanbanCLI::getSuperTask, STRING, 2, (kaba, c0, c1),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
)

CPP_FUNCTION_NEW(KBgetFrame, KanbanCLI::getFrame, STRING, 1, (kaba, c0),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
)

CPP_FUNCTION_NEW(KBgetKanban, KanbanCLI::getKanban, STRING, 0, (kaba))


CPP_FUNCTION_NEW(KBmarkTask, KanbanCLI::markTask, STRING, 3, (kaba, c0, c1, c2),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(2, UNSIGNED_LONG)
)


CPP_FUNCTION_NEW(KBunmarkTask, KanbanCLI::unmarkTask, STRING, 3, (kaba, c0, c1, c2),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(2, UNSIGNED_LONG)
)


CPP_FUNCTION_NEW(KBmoveSuperTask, KanbanCLI::moveSuperTask, STRING, 3, (kaba, c0, c1, c2, cforce),
	CPP_ARG_ASSEMBLY_POS(0, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(1, UNSIGNED_LONG)
	CPP_ARG_ASSEMBLY_POS(2, UNSIGNED_LONG)
	CPP_ARG_FLAG(force)
)


CPP_FUNCTION_NEW(KBOpen, KanbanCLI::Open, STRING, 1, (kaba, c0),
	CPP_ARG_ASSEMBLY_POS(0, STRING)
)


CPP_FUNCTION_NEW(KBSave, KanbanCLI::Save, STRING, 0, (kaba))


CPP_FUNCTION_NEW(KBgetKbName, KanbanCLI::getKbName, STRING, 0, (kaba))


CPP_FUNCTION_NEW(KBsetKbName, KanbanCLI::setKbName, STRING, 1, (kaba, c0),
	CPP_ARG_ASSEMBLY_POS(0, STRING)
)


int main() {
    cs::CerealShell cs;

    cs.newFunction("task_new", KBnewTask);
    cs.newFunction("task_del", KBdeleteTask);
    cs.newFunction("task_get", KBgetTask);
    cs.newFunction("task_mark", KBmarkTask);
    cs.newFunction("task_unmark", KBunmarkTask);

    cs.newFunction("stask_del", KBdeleteSuperTask);
    cs.newFunction("stask_new", KBnewSuperTask);
    cs.newFunction("stask_get", KBgetSuperTask);
    cs.newFunction("stask_move", KBmoveSuperTask);

    cs.newFunction("frame_new", KBnewFrame);
    cs.newFunction("frame_get", KBgetFrame);
    cs.newFunction("frame_del", KBdeleteFrame);

    cs.newFunction("kanban_get", KBgetKanban);
    cs.newFunction("kanban_open", KBOpen);
    cs.newFunction("kanban_save", KBSave);
    cs.newFunction("kanban_getname", KBgetKbName);
    cs.newFunction("kanban_setname", KBsetKbName);

    cs.initLoop("KanBan > ");
}

/*
 * Salvamento de arquivo concertado
 * agora salva no HOME
 * atualizado com o Cereal Shell
 */
