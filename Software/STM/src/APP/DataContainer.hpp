/**
 * DataContainer.hpp
 *
 *  Created on: 10-03-2019
 *  @author: Paweł Warzecha
 */

#ifndef APP_DATACONTAINER_HPP_
#define APP_DATACONTAINER_HPP_

#include <GUI.hpp>

#include <Screens/Counter.hpp>
#include <Screens/Hour.hpp>
#include <Screens/Shapes.hpp>
#include <Screens/Sound.hpp>
#include <Screens/StateAccel.hpp>
#include <Screens/StateArrows.hpp>
#include <Screens/StateButtonHandler.hpp>
#include <Screens/StateButtons.hpp>
#include <Screens/StateHourglass.hpp>
#include <Screens/StateMario.hpp>
#include <Screens/StateNorth.hpp>
#include <Screens/StateSand.hpp>
#include <Screens/Temperature.hpp>
#include <Screens/Text.hpp>

enum class Signal
{
    BUTTON_LEFT,
    BUTTON_RIGHT,
    BUTTON_UP,
    BUTTON_DOWN
};

class DataContainer
{
public:
    static DataContainer & get();

    StateMario Mario{};
    StateArrows Arrows{};
    StateHourglass Hourglass{};
    StateNorth North{BSP::get().magnetometer};
    Counter CounterView{};
    StateAccel Accel{BSP::get().accelerometer};
    StateButtons Buttons{};
    StateSand Sand{BSP::get().accelerometer};
    Hour StateHour{};
    Temperature temperature{};
    ShapesScreen Shapes{};
    TextScreen text{};
    SoundScreen sound{};
    StateButtonHandler ButtonHandler{};

    std::array<Transition, 14> transitions;

    GUI stateMachine;

private:
    DataContainer();
};

#endif /* APP_DATACONTAINER_HPP_ */
