/**
 * DataContainer.cpp
 *
 *  Created on: 10-03-2019
 *  @author: Paweł Warzecha
 */

#include "DataContainer.hpp"

#include <GUI.hpp>

#include <BSP/BSP.hpp>

DataContainer::DataContainer()
: transitions{Transition{.source_canvas = &Mario, .trigger = Signal::BUTTON_UP, .target_canvas = &Shapes},
              Transition{.source_canvas = &Shapes, .trigger = Signal::BUTTON_UP, .target_canvas = &ButtonHandler},
              Transition{.source_canvas = &ButtonHandler, .trigger = Signal::BUTTON_UP, .target_canvas = &Hourglass},
              Transition{.source_canvas = &Hourglass, .trigger = Signal::BUTTON_UP, .target_canvas = &North},
              Transition{.source_canvas = &North, .trigger = Signal::BUTTON_UP, .target_canvas = &text},
              Transition{.source_canvas = &text, .trigger = Signal::BUTTON_UP, .target_canvas = &sound},
              Transition{.source_canvas = &sound, .trigger = Signal::BUTTON_UP, .target_canvas = &StateHour},
              Transition{.source_canvas = &StateHour, .trigger = Signal::BUTTON_UP, .target_canvas = &Arrows},
              Transition{.source_canvas = &Arrows, .trigger = Signal::BUTTON_UP, .target_canvas = &Accel},
              Transition{.source_canvas = &Accel, .trigger = Signal::BUTTON_UP, .target_canvas = &CounterView},
              Transition{.source_canvas = &CounterView, .trigger = Signal::BUTTON_UP, .target_canvas = &Buttons},
              Transition{.source_canvas = &Buttons, .trigger = Signal::BUTTON_UP, .target_canvas = &Sand},
              Transition{.source_canvas = &Sand, .trigger = Signal::BUTTON_UP, .target_canvas = &temperature},
              Transition{.source_canvas = &(DataContainer::temperature), .trigger = Signal::BUTTON_UP, .target_canvas = &Mario}},
  stateMachine{BSP::get().frame_buffer1.data(), BSP::get().frame_buffer2.data(), {transitions}, &Mario, [](uint8_t * new_frame_buffer) {
                   BSP::get().display.set_frame_buffer({new_frame_buffer, BSP::DISPLAY_HEIGHT * BSP::DISPLAY_WIDTH});
               }}
{
}

DataContainer & DataContainer::get()
{
    static DataContainer instance;
    return instance;
}
