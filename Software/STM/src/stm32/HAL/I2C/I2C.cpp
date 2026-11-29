/**
 *  @file I2C.hpp
 *
 *  @brief Wrapper for the I2Cs.
 *
 *  Created on: 02-02-2025
 *  @author: Paweł Warzecha
 */

#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>

#include <HAL/DMA.hpp>
#include <HAL/Register.hpp>
#include <cmsis_bridge/cmsis_bridge.hpp>

#include "HAL/types.hpp"
#include <HAL/Clock.hpp>
#include <HAL/GPIO.hpp>
#include <HAL/I2C.hpp>
#include <HAL/SysConfig.hpp>

namespace
{
constexpr static uint8_t DIGITAL_FILTER_FIELD_BIT_LENGTH{4};
constexpr static uint8_t TRANSFER_SIZE_FIELD_BIT_LENGTH{8};
constexpr static uint8_t DATA_FIELD_BIT_LENGTH{8};
constexpr static uint8_t PRESCALER_FIELD_BIT_LENGTH{4};
constexpr static uint8_t DATA_SETUP_FIELD_BIT_LENGTH{4};
constexpr static uint8_t DATA_HOLD_FIELD_BIT_LENGTH{4};
constexpr static uint8_t SCL_HIGH_FIELD_BIT_LENGTH{8};
constexpr static uint8_t SCL_LOW_FIELD_BIT_LENGTH{8};
constexpr static uint8_t DIRECTION_BIT_LENGTH{1};

constexpr static uint8_t REGISTER_OFFSET_7BIT_ADDRESS{1};
constexpr static uint8_t REGISTER_OFFSET_10BIT_ADDRESS{0};
constexpr static uint8_t REGISTER_OFFSET_DIRECTION_ADDRESS{10};

static constexpr uint8_t ENABLE_BIT_POSITION{0};
static constexpr uint8_t ANALOG_FILTER_STATE_BIT_POSITION{12};
}  // namespace

using namespace I2C_Types;

I2C::I2C(Clock & clock, SysConfig & sys_config, I2C_Types::I2CNumber i2c, GPIO & scl, GPIO & sda, float frequency, DMA * dma)
: CR1(to_address(i2c, I2C_Types::Register::CR1)), CR2(to_address(i2c, I2C_Types::Register::CR2)), ICR(to_address(i2c, I2C_Types::Register::ICR)),
  ISR(to_address(i2c, I2C_Types::Register::ISR)), OAR1(to_address(i2c, I2C_Types::Register::OAR1)), OAR2(to_address(i2c, I2C_Types::Register::OAR2)),
  PECR(to_address(i2c, I2C_Types::Register::PECR)), RXDR(to_address(i2c, I2C_Types::Register::RXDR)), TIMEOUTR(to_address(i2c, I2C_Types::Register::TIMEOUTR)),
  TIMINGR(to_address(i2c, I2C_Types::Register::TIMINGR)), TXDR(to_address(i2c, I2C_Types::Register::TXDR)), dma_(dma), i2c_number_(i2c), sys_config(sys_config)
{
    clock.enable_clock_for(to_peripheral(i2c));
    clock.set_clock_source_for(to_peripheral_with_clock_select(i2c), ClockSource::SYSTEM_CLOCK);

    if (i2c != I2C_Types::I2CNumber::I2C_4)
    {
        scl.set_as_i2c_pin(GPIO_Types::AlternateFunction::AF4);
        sda.set_as_i2c_pin(GPIO_Types::AlternateFunction::AF4);  // make it generic
    }
    else
    {
        scl.set_as_i2c_pin(GPIO_Types::AlternateFunction::AF5);
        sda.set_as_i2c_pin(GPIO_Types::AlternateFunction::AF5);  // make it generic
    }

    set_frequency(frequency);

    constexpr uint16_t FAST_MODE_PLUS_MIN_FREQUENCY{400};
    if (frequency > FAST_MODE_PLUS_MIN_FREQUENCY)
    {
        set_mode(I2C_Types::Mode::FAST_PLUS);
        sda.set_fast_mode_plus();
        scl.set_fast_mode_plus();
    }

    enable();
}

void I2C::enable()
{
    CR1.set_bit(ENABLE_BIT_POSITION);
}

void I2C::disable()
{
    CR1.clear_bit(ENABLE_BIT_POSITION);
}

void I2C::enable_interrupt(Interrupt interrupt)
{
    CR1.set_bit(to_bit_position(interrupt));
}

void I2C::disable_interrupt(Interrupt interrupt)
{
    CR1.clear_bit(to_bit_position(interrupt));
}

void I2C::set_digital_filter(DigitalFilter digital_filter)
{
    static constexpr uint8_t DIGITAL_FILTER_VALUE_POSITION{8};

    CR1.set_value(to_value(digital_filter), DIGITAL_FILTER_VALUE_POSITION, DIGITAL_FILTER_FIELD_BIT_LENGTH);
}

void I2C::enable_analog_filter()
{
    CR1.set_bit(ANALOG_FILTER_STATE_BIT_POSITION);
}

void I2C::disable_analog_filter()
{
    CR1.clear_bit(ANALOG_FILTER_STATE_BIT_POSITION);
}

void I2C::enable_dma_request(DMARequest dma_request)
{
    CR1.set_bit(to_bit_position(dma_request));
}

void I2C::disable_dma_request(DMARequest dma_request)
{
    CR1.clear_bit(to_bit_position(dma_request));
}

void I2C::set_slave_address(uint16_t slave_address, AddressLength address_length)
{
    static constexpr uint8_t ADDRESS_LENGTH_BIT_POSITION{11};

    if (address_length == AddressLength::bits7)
    {
        constexpr static uint8_t I2C_7_BIT_ADDRESS_VALUE_LENGTH{10};

        CR2.set_value(slave_address, REGISTER_OFFSET_7BIT_ADDRESS, I2C_7_BIT_ADDRESS_VALUE_LENGTH);
        CR2.clear_bit(ADDRESS_LENGTH_BIT_POSITION);
    }
    else
    {
        constexpr static uint8_t I2C_10_BIT_ADDRESS_VALUE_LENGTH{10};

        CR2.set_value(slave_address, REGISTER_OFFSET_10BIT_ADDRESS, I2C_10_BIT_ADDRESS_VALUE_LENGTH);
        CR2.set_bit(ADDRESS_LENGTH_BIT_POSITION);
    }
}

void I2C::write_data(const std::span<const uint8_t> data)
{
    while (is_busy())
        ;

    uint8_t u8TransferSize{};
    size_t bytes_to_send{data.size()};
    size_t current_byte{0};

    set_transfer_direction(I2C_Types::TransferDirection::WRITE);

    while (bytes_to_send > 0)
    {
        if (bytes_to_send > std::numeric_limits<uint8_t>::max())
        {
            u8TransferSize = std::numeric_limits<uint8_t>::max();
            enable_option(Option::Reload);
        }
        else
        {
            u8TransferSize = bytes_to_send;
            disable_option(Option::Reload);
        }

        bytes_to_send -= u8TransferSize;

        set_transfer_size(u8TransferSize);
        enable_option(Option::AutoEnd);

        start_transfer();

        while (u8TransferSize-- > 0)
        {
            set_data_to_be_send(data[current_byte++]);
            while (false == is_transfer_completed())
                ;
        }
    }

    while (is_busy())
        ;
}

void I2C::write_data_dma(std::span<uint8_t> data)
{
    dma_->enable_memory_increment();

    dma_->set_memory_address(reinterpret_cast<intptr_t>(data.data()));  // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)

    dma_->set_peripheral_address(TXDR.get_address());
    dma_->set_read_direction(DMA_Types::ReadDirection::ReadFromMemory);
    dma_->set_memory_size(DMA_Types::DataSize::Bits8);
    dma_->set_peripheral_size(DMA_Types::DataSize::Bits8);
    dma_->set_transfer_size(data.size());

    set_transfer_size(data.size());
    start_transfer();

    enable_dma_request(DMARequest::Transmit);
    dma_->enable();
}

void I2C::set_transfer_direction(TransferDirection direction)
{
    CR2.set_value(to_value(direction), REGISTER_OFFSET_DIRECTION_ADDRESS, DIRECTION_BIT_LENGTH);
}

std::span<uint8_t> I2C::read_data(std::span<uint8_t> received_data)
{
    uint8_t u8TransferSize{};
    size_t bytes_to_read{received_data.size()};
    size_t current_byte{0};

    set_transfer_direction(I2C_Types::TransferDirection::READ);

    while (bytes_to_read > 0)
    {
        if (bytes_to_read > std::numeric_limits<uint8_t>::max())
        {
            u8TransferSize = std::numeric_limits<uint8_t>::max();
            enable_option(Option::Reload);
        }
        else
        {
            u8TransferSize = bytes_to_read;
            disable_option(Option::Reload);
        }

        bytes_to_read -= u8TransferSize;

        set_transfer_size(u8TransferSize);
        enable_option(Option::AutoEnd);

        start_transfer();

        while (u8TransferSize-- > 0)
        {
            while (false == is_data_received())
                ;
            received_data[current_byte++] = RXDR.get_value(0, std::numeric_limits<uint8_t>::digits);
        }
    }

    return received_data;
}

std::span<uint8_t> I2C::read_data_from_register(uint8_t register_address, std::span<uint8_t> received_data)
{
    write_data({&register_address, 1});
    return read_data(received_data);
}

void I2C::set_timing(uint8_t u8Prescaler, uint8_t u8DataSetup, uint8_t u8DataHold, uint8_t u8SCLHigh, uint8_t u8SCLLow)
{
    static constexpr uint8_t PRESCALER_VALUE_POSITION{28};
    TIMINGR.set_value(u8Prescaler, PRESCALER_VALUE_POSITION, PRESCALER_FIELD_BIT_LENGTH);

    static constexpr uint8_t DATA_SETUP_VALUE_POSITION{20};
    TIMINGR.set_value(u8DataSetup, DATA_SETUP_VALUE_POSITION, DATA_SETUP_FIELD_BIT_LENGTH);

    static constexpr uint8_t DATA_HOLD_VALUE_POSITION{16};
    TIMINGR.set_value(u8DataHold, DATA_HOLD_VALUE_POSITION, DATA_HOLD_FIELD_BIT_LENGTH);

    static constexpr uint8_t SCL_HIGH_VALUE_POSITION{8};
    TIMINGR.set_value(u8SCLHigh, SCL_HIGH_VALUE_POSITION, SCL_HIGH_FIELD_BIT_LENGTH);

    static constexpr uint8_t SCL_LOW_VALUE_POSITION{0};
    TIMINGR.set_value(u8SCLLow, SCL_LOW_VALUE_POSITION, SCL_LOW_FIELD_BIT_LENGTH);
}

void I2C::set_stop_callback(std::function<void()> callback)
{
    stop_callback_ = std::move(callback);
}

void I2C::transfer_stop_callback()
{
    if (stop_callback_)
    {
        stop_callback_();
    }
    clear_transfer_stop_interrupt();
}

void I2C::clear_transfer_stop_interrupt()
{
    constexpr uint8_t CLEAR_STOP_FLAG_POSTION{5};
    ICR.set_bit(CLEAR_STOP_FLAG_POSTION);
}

DMA * I2C::get_dma()
{
    return dma_;
}

bool I2C::is_transfer_completed() const
{
    static constexpr uint8_t TRANSMIT_EMPTY_BIT_POSITION{0};
    return ISR.get_bit(TRANSMIT_EMPTY_BIT_POSITION) == 1;
}

bool I2C::is_data_received() const
{
    static constexpr uint8_t RECEIVE_NOT_EMPTY_BIT_POSITION{2};
    return ISR.get_bit(RECEIVE_NOT_EMPTY_BIT_POSITION) == 1;
}

void I2C::set_transfer_size(uint8_t u8TransferSize)
{
    static constexpr uint8_t TRANSFER_SIZE_POSITION{16};
    CR2.set_value(u8TransferSize, TRANSFER_SIZE_POSITION, TRANSFER_SIZE_FIELD_BIT_LENGTH);
}

void I2C::set_data_to_be_send(uint8_t u8DataToSend)
{
    static constexpr uint8_t TX_DATA_POSITION{0};
    TXDR.set_value(u8DataToSend, TX_DATA_POSITION, DATA_FIELD_BIT_LENGTH);
}

void I2C::enable_option(Option option)
{
    CR2.set_bit(to_bit_position(option));
}
void I2C::disable_option(Option option)
{
    CR2.clear_bit(to_bit_position(option));
}

void I2C::start_transfer()
{
    static constexpr uint8_t START_BIT_POSITION{13};
    CR2.set_bit(START_BIT_POSITION);
}
void I2C::stop_transfer()
{
    static constexpr uint8_t STOP_BIT_POSITION{14};
    CR2.set_bit(STOP_BIT_POSITION);
}

void I2C::set_frequency(float frequency)
{

    constexpr uint8_t max_prescaler = 16;
    constexpr uint8_t max_num_of_ticks = 255;

    const float scl_low_period = 1.f / frequency / 2.f;
    const float clock_period = 1.f / 80'000'000.f;  // clock_frequency

    uint8_t found_prescaller = std::numeric_limits<uint8_t>::max();
    uint8_t found_num_of_ticks = std::numeric_limits<uint8_t>::max();
    float error = std::numeric_limits<float>::max();

    for (uint8_t prescaller{1}; prescaller <= max_prescaler; ++prescaller)
    {
        const float prescaled_clock_low_period{clock_period * static_cast<float>(prescaller)};
        const float num_of_ticks{scl_low_period / prescaled_clock_low_period};

        if (num_of_ticks <= max_num_of_ticks and num_of_ticks > 0)
        {
            const float current_error = std::abs((prescaled_clock_low_period * std::floor(num_of_ticks)) - scl_low_period);

            if (current_error < error)
            {
                error = current_error;
                found_prescaller = prescaller;
                found_num_of_ticks = static_cast<uint8_t>(num_of_ticks);
            }
        }
    }
    set_timing(found_prescaller - 1, 2, 2, found_num_of_ticks - 1, found_num_of_ticks - 1);
}

void I2C::set_mode(I2C_Types::Mode mode)
{
    if (mode == I2C_Types::Mode::FAST_PLUS)
    {
        sys_config.set_fast_mode_plus(i2c_number_);
    }
}

[[nodiscard]] bool I2C::is_busy() const
{
    constexpr uint8_t BUSY_BIT_POSITION{15};
    return ISR.get_bit(BUSY_BIT_POSITION);
}