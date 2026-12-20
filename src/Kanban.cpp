#include "Kanban.hpp"
#include "Data.hpp"
#include "MasterFrame.hpp"
#include "Payload.hpp"
#include "SuperTask.hpp"
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <iostream>
#include <string>

#define DATA_FILE_EXT ".kb"


void kb::Kanban::makeDataDir() {
	std::filesystem::create_directories(makeDataPath());
}

std::string kb::Kanban::makeDataPath(std::string kb_name, bool home) {
	std::string dir = app_data_path + DATA_DIR;
	if(home) {
		const char* hm = getenv("HOME");
		dir = hm + ("/" + dir);
	}

	if(kb_name.empty()) {return dir;}
	return dir + kb_name + DATA_FILE_EXT;
}



kb::BasePayLoad kb::Kanban::Open(std::string name) {
    std::ifstream file;
    if(name.empty())
        {return {NO_INPUT, makeDataPath("???"), "NO_NAME"};}
    auto final_path = makeDataPath(name);

    file.open(final_path, std::ios::in | std::ios::app | std::ios::binary);
    if(!file) {return {FAIL, final_path, "FATAL_ERROR"};}

    auto buffer = kb::DataManager::load(file, final_path);
    file.close();

    if(buffer.has_value()) {
        kanban = buffer.value();
        this->kb_name = name;
        return {SUCCESS, this->kanban};
    }
    else {return {FAIL, final_path, "FAIL_READ"};}
}


kb::BasePayLoad kb::Kanban::Save() {
   	std::ofstream file;
   	if(this->kb_name.empty())
       	{return {NO_INPUT, makeDataPath("???"), "NO_NAME"};}

    auto final_path = makeDataPath(this->kb_name);
    file.open(final_path , std::ios::out | std::ios::binary | std::ios::trunc);
    if(!file) {return {FAIL, final_path, "FAIL_OPEN"};}

    kb::DataManager::save(file, this->kanban);
    file.close();
    return {SUCCESS, this->kanban};
}


kb::BasePayLoad kb::Kanban::setKanbanName(const std::string name) {
	if(name.empty()) {return {kb::Status::NO_INPUT, "<EMPTY>"};}
	this->kb_name = name;

	return {kb::Status::SUCCESS, name};
}


kb::BasePayLoad kb::Kanban::getKanbanName() const {
	if(kb_name.empty()) {return {kb::Status::EMPTY, "<NAMELESS>"};}
	return {kb::Status::SUCCESS, kb_name};
}


kb::BasePayLoad kb::Kanban::clear() {
	this->kanban.clear();
	return {SUCCESS, this->kanban};
}


kb::BasePayLoad kb::Kanban::newTask(index frame, index super_task, const std::string& title, const std::string& description) {
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    auto res = st->newSubTask({title, description});
    if(res.second == nullptr) {return {DUPLICATED, title};}

    return {SUCCESS, res.first};
}


kb::BasePayLoad kb::Kanban::newSuperTask(index frame, const std::string& title, const std::string& description) {
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto res = f->newSuperTask(title, description);
    if(res.second == nullptr) {return {DUPLICATED, title};}

    return {SUCCESS, res.first};
}


kb::BasePayLoad kb::Kanban::newFrame(const std::string& name) {
    auto res = kanban.newFrame(name);
    if(res.second == nullptr) {return {DUPLICATED, name};}

    return {SUCCESS, res.first};
}


kb::BasePayLoad kb::Kanban::deleteTask(index frame, index super_task, index task, bool force)
{
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    auto* t = st->getTask(task);
    if(t == nullptr) {return {TASK_NOT_FOUND, task};}

    auto tmp = t->getTitle();
    if(!t->Markable() && !force) {return {INCOMPLETE_MARK, *t};}
    if(!st->deleteSubTask(task, force)) {return {FAIL, *t};}
    else return {SUCCESS, tmp};
}


kb::BasePayLoad kb::Kanban::deleteSuperTask(index frame, index super_task, bool force)
{
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    auto tmp = st->getTitle();
    if(!st->Markable() && !force) {return {INCOMPLETE_MARK, *st};}
    else if(!f->deleteSuperTask(super_task, force)) {return {FAIL, *st};}
    else return {SUCCESS, tmp};
}


kb::BasePayLoad kb::Kanban::deleteFrame(index frame, bool force)
{
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto tmp = f->getName();
    if(!f->Markable() && !force) {return {INCOMPLETE_MARK, *f};}
    else if(kanban.deleteFrame(frame, force) != SUCCESS) {return {FAIL, *f};}
    else return {SUCCESS, tmp};
}


kb::BasePayLoad kb::Kanban::getTask(index frame, index super_task, index task)
{
 auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    auto* t = st->getTask(task);
    if(t == nullptr) {return {TASK_NOT_FOUND, task};}

    return {SUCCESS, *t};
}


kb::BasePayLoad kb::Kanban::getSuperTask(index frame, index super_task)
{
	auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    return {SUCCESS, *st};
}


kb::BasePayLoad kb::Kanban::getFrame(index frame)
{
	auto* f = kanban.getFrame(frame);
    	if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

     	return {SUCCESS, *f};
}

kb::BasePayLoad kb::Kanban::getKanban()
{
	return {SUCCESS, kanban, this->kb_name};
}


kb::BasePayLoad kb::Kanban::markTask(index frame, index super_task, index task)
{
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    auto* t = st->getTask(task);
    if(t == nullptr) {return {TASK_NOT_FOUND, task};}

    t->Mark(true);
    return {SUCCESS, *t};
}


kb::BasePayLoad kb::Kanban::unmarkTask(index frame, index super_task, index task)
{
    auto* f = kanban.getFrame(frame);
    if(f == nullptr) {return {FRAME_NOT_FOUND, frame};}

    auto* st = f->getSuperTask(super_task);
    if(st == nullptr) {return {SUPER_TASK_NOT_FOUND, super_task};}

    auto* t = st->getTask(task);
    if(t == nullptr) {return {TASK_NOT_FOUND, task};}

    t->unMark();
    return {SUCCESS, *t};
}



kb::BasePayLoad kb::Kanban::moveSuperTask(
	index origin_frame,
	index super_task,
	index dest_frame,
 	bool force
) {
    auto res = kanban.mvSuperTask(origin_frame, super_task, dest_frame, force);

    	switch (res.second) {
        	case SUCCESS:
            	return {SUCCESS, res.first};
         	case SUPER_TASK_NOT_FOUND:
            	return {SUPER_TASK_NOT_FOUND, res.first};
          	case FRAME_NOT_FOUND:
            	return {FRAME_NOT_FOUND, res.first};
           	case INCOMPLETE_MARK:
            	return {INCOMPLETE_MARK, origin_frame};
            case DUPLICATED:
            	return {DUPLICATED, origin_frame};
            default:
            	return {FAIL, origin_frame};
    }
}
