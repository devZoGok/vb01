#ifndef GUI_ELEMENT_H
#define GUI_ELEMENT_H

#include "vector.h"

namespace vb01{
	class Node;
	class Text;
}

namespace vb01Gui{
    enum GuiElementType {BUTTON, LISTBOX, CHECKBOX, SLIDER, TEXTBOX, GUI_RECTANGLE, TEXT, MUSIC};

    class GuiElement{
        public:
            GuiElement(vb01::Vector3, vb01::Vector2, GuiElementType);
            virtual ~GuiElement();
            void virtual update();
            // inline void setElementType(std::string type){elementType = type;}
            // inline std::string getElementType(){return elementType;}
            inline vb01::Vector3 getPosition(){return pos;} 
			inline vb01::Vector2 getSize(){return size;} 
            inline GuiElementType getElementType(){return elementType;}
            inline void setPosition(Vector3 pos){this->pos = pos;}
            inline bool isVisible(){return visible;}
			inline void setVisible(bool v){this->visible = v;}


        protected:
            // std::string elementType;
            vb01::Vector3 pos;
			vb01::Vector2 size;
            GuiElementType elementType;
            bool visible = true;
    };
}
#endif