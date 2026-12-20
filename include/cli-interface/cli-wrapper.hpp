#include "Kanban.hpp"
#include "SuperTask.hpp"
#include <string>

static std::string MARKDED = "[X]";
static std::string UNMARKDED = "[ ]";
static std::string SEPARATOR = " | ";

static std::string STATUS[] = {
	"Desmarcado",
      "Marcado",
      "Sucesso",
      "Falha",
      "Tarefa não encontrada",
      "Super Tarefa não encontrada",
      "Quadro não encontrado",
      "Duplicado",
      "Sub Tarefas incompletas",
      "Sem entrada"
};

namespace KanbanCLI
{

std::string newTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	const std::string& title,
	const std::string& description
);

std::string newSuperTask(
	kb::Kanban& kanban,
	kb::index frame,
	const std::string& title,
	const std::string& description);


std::string newFrame(kb::Kanban& kanban, const std::string& name);


std::string deleteTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	kb::index task,
	bool force
);


std::string deleteSuperTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	bool force
);


std::string deleteFrame(kb::Kanban& kanban, kb::index frame, bool force);


std::string getTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	kb::index task
);

std::string getSuperTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task
);

std::string getFrame(kb::Kanban& kanban, kb::index frame);

std::string getKanban(kb::Kanban& kanban);


std::string markTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	kb::index task
);

std::string markSuperTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	bool force
);


std::string unmarkTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task,
	kb::index task
);


std::string unmarkSuperTask(
	kb::Kanban& kanban,
	kb::index frame,
	kb::index super_task
);


std::string moveSuperTask(
	kb::Kanban& kanban,
	kb::index origin_frame,
	kb::index super_task,
	kb::index dest_frame,
	bool force
);


std::string Open(kb::Kanban& kanban, std::string name);

std::string Save(kb::Kanban& kanban);

std::string getKbName(kb::Kanban& kanban);

std::string setKbName(kb::Kanban& kanban, const std::string name);
}
