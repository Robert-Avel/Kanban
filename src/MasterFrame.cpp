#include "MasterFrame.hpp"
#include "SuperTask.hpp"
#include <cstddef>
#include <cstdint>


bool kb::MasterFrame::Markable(Frame& f) 
{
    for(auto& st: f) {
        if(!st.getMark()) {return false;}
    }
    return true;
}


bool kb::MasterFrame::duplicated(const std::string& name) 
{
    for (auto& fr : frames) {
        if(fr.getName() == name) {return true;}
    }
    return false;
}


std::list<kb::Frame>::iterator kb::MasterFrame::getIterator(kb::index i) 
{
	auto it = this->frames.begin();
	size_t i_ = 0;
	while(it != this->frames.end()) {
		if(i == i_) {
			return it;
		}
		i_++; it++;
	}
	return this->frames.end();
}


std::pair<kb::index, kb::Status> kb::MasterFrame::moveTask(kb::Frame& origin_fram, kb::SuperTask& task, kb::Frame& dest_frame) {
    auto _task = dest_frame.newSuperTask(task);
    if(_task.second == nullptr) {return {SIZE_MAX, DUPLICATED};}

    if(!origin_fram.deleteSuperTask(task.getTitle(), true)) {return {SIZE_MAX, FAIL};}

    for(auto& t: *_task.second) {
        t.unMark();
    }
    return {_task.first, SUCCESS};
}



kb::Frame* kb::MasterFrame::getFrame(size_t index) {
	auto it = this->getIterator(index);
	if(it == this->endIterator()) {return nullptr;}
    return &*it;
}



std::pair<size_t, kb::Frame*> kb::MasterFrame::getFrame(const std::string& name) {
    size_t i = 0;
    for(auto& f: frames) {
        if(f.getName() == name) {return {i, &f};}
        i++;
    }
    return {SIZE_MAX, nullptr};
}


std::pair<size_t, kb::Frame*> kb::MasterFrame::newFrame(kb::Frame f) {
    if(duplicated(f.getName())) {return {SIZE_MAX, nullptr};}

    frames.push_back(f);
    return getFrame(f.getName());
}


std::pair<kb::index, kb::Status> kb::MasterFrame::mvSuperTask(size_t origin_frame_index, size_t task_index, size_t dest_frame_index, bool force) {
    auto ori_fr = getFrame(origin_frame_index);
    if(ori_fr == nullptr) {return {origin_frame_index, FRAME_NOT_FOUND};}

    auto dest_fr = getFrame(dest_frame_index);
    if(dest_fr == nullptr) {return {dest_frame_index, FRAME_NOT_FOUND};}

    auto task = ori_fr->getSuperTask(task_index);
    if(task == nullptr) {return {task_index, TASK_NOT_FOUND};}

    if(!task->Markable() && !force) {return {SIZE_MAX, INCOMPLETE_MARK};}

    return moveTask(*ori_fr, *task, *dest_fr);
}


std::pair<size_t, kb::Frame*> kb::MasterFrame::newFrame(std::string name) {
    if(duplicated(name)) {return {SIZE_MAX, nullptr};}
    frames.push_back({name});
    return getFrame(name);
}


kb::Status kb::MasterFrame::deleteFrame(kb::index frame_index, bool force) {
	auto target = this->getIterator(frame_index);
	if(target == this->endIterator()) {return FRAME_NOT_FOUND;}
	if(this->Markable(*target) || force) {
		this->frames.erase(target);
		return SUCCESS;
	}
	return INCOMPLETE_MARK;
}


kb::Status kb::MasterFrame::moveFrame(kb::index origin, kb::index target) {
	if(target >= this->frames.size()) {return kb::Status::OUT_OF_RANGE;}

	auto origin_it = this->getIterator(origin);
	if(origin_it == this->endIterator()) {return FRAME_NOT_FOUND;}

	auto target_it = this->getIterator(target);
	if(target_it == this->endIterator()) {return OUT_OF_RANGE;}

	this->frames.insert(target_it, *origin_it);
	this->frames.erase(origin_it);
	return SUCCESS;
}
