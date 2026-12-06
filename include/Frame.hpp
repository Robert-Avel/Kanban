#ifndef FRAME_HPP
#define FRAME_HPP

#include "SuperTask.hpp"
#include <cstddef>
#include <string>
#include <list>
namespace kb
{
	//criar especialização de frame para tarefas arquivadas e concluidas. ou flags
	class Frame {
       	std::string name;
       	std::list<kb::SuperTask> tasks;

       	bool force_on_delete;
       	bool force_on_move;

		inline bool deletable(const kb::SuperTask st, bool force)
			{
				return st.getMark() || force;
			}

	    bool duplicated(const std::string& title);

		// CENTRALIZAR GETTERS DE ITERATORS

		std::list<kb::SuperTask>::iterator getIterator(kb::index i);
		std::list<kb::SuperTask>::iterator endIterator();

	    public:
            Frame() = delete;
            Frame(std::string name_): name(name_) {}

            std::pair<index, kb::SuperTask*> newSuperTask(std::string title_, std::string description_);
            std::pair<index, kb::SuperTask*> newSuperTask(kb::SuperTask& st);

            bool deleteSuperTask(index index, bool force);
            bool deleteSuperTask(std::string title_, bool force);
            void clear() {tasks.clear();}

            const std::string& getName() const {return name;}
            std::pair<index, kb::SuperTask*> getSuperTask(std::string title);
            kb::SuperTask* getSuperTask(index index);

            auto begin() const {return tasks.cbegin();}
            auto end() const {return tasks.cend();}

            auto begin() {return tasks.begin();}
            auto end() {return tasks.end();}

            bool Markable();
            size_t size() const {return tasks.size();}
    };
};

#endif
