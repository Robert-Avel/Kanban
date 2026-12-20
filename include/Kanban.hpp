#ifndef KANBAN_HPP
#define KANBAN_HPP

#include "MasterFrame.hpp"
#include "Payload.hpp"
#include <string>

#define DATA_DIR "LKanban/"

namespace kb
{
    class Kanban {
        kb::MasterFrame kanban;
        std::string app_data_path;
        std::string kb_name;

        void makeDataDir();
        inline std::string makeDataPath(std::string kb_name = "", bool home = true);

        public:
            Kanban(std::string appdata_path): app_data_path(appdata_path) {
            	makeDataDir();
            }


            BasePayLoad Open(std::string name);
            BasePayLoad Save();

            BasePayLoad getKanbanName() const;
            BasePayLoad setKanbanName(const std::string name);

            BasePayLoad clear();

            BasePayLoad newTask(index frame, index super_task, const std::string& title, const std::string& description);
            BasePayLoad newSuperTask(index frame, const std::string& title, const std::string& description);
            BasePayLoad newFrame(const std::string& name);

            BasePayLoad deleteTask(index frame, index super_task, index task, bool force);
            BasePayLoad deleteSuperTask(index frame, index super_task, bool force);
            BasePayLoad deleteFrame(index frame, bool force);

            BasePayLoad getTask(index frame, index super_task, index task);
            BasePayLoad getSuperTask(index frame, index super_task);
            BasePayLoad getFrame(index frame);
            BasePayLoad getKanban();

            BasePayLoad markTask(index frame, index super_task, index task);

            BasePayLoad unmarkTask(index frame, index super_task, index task);

            BasePayLoad moveSuperTask(index origin_frame, index super_task, index dest_frame, bool force);

            auto begin() const {return this->kanban.begin();}
            auto end() const {return this->kanban.end();}
            size_t size() const {return kanban.size();}
    };
};

#endif
