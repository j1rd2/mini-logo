#pragma once
#include <string>

class Console 
{
    private:
        std::string inputBuffer;
        std::string submittedCommand;
        bool commandReady {false};
    
    public:
        void update();
        void draw() const;
        bool hasSubmittedCommand() const;
        std::string consumeSubmittedCommand();
};