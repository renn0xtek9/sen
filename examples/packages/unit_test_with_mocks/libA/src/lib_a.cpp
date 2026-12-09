// === lib_a.cpp =======================================================================================================
//                                               Sen Infrastructure
//                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
//                                    See the LICENSE.txt file for more information.
//                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
// =====================================================================================================================

#include "libA.h"
#include "sen/kernel/component_api.h"

#include <iostream>
#include <memory>

namespace libA
{

ObjectA2Impl::~ObjectA2Impl() = default;
[[nodiscard]] int32_t ObjectA2Impl::getValueBImpl() const { return valueB_; }
void ObjectA2Impl::setValueBImpl(int32_t value) { valueB_ = value; }
void ObjectA2Impl::callEventBImpl() { someEventInA2(); }

ObjectA1Impl::~ObjectA1Impl() = default;

void ObjectA1Impl::registered(sen::kernel::RegistrationApi& api) { bus_ = api.getSource("test.case"); }

void ObjectA1Impl::doSomethingImpl() override { std::cout << "Something is done" << std::endl; }
[[nodiscard]] double ObjectA1Impl::computeSomeValue(int input) const override { return static_cast<double>(input + 3); }
std::string ObjectA1Impl::findSomeItem(const std::string& input) override
{
  somePrivateString = input;
  return somePrivateString;
}

void ObjectA1Impl::publishObjectBOnBusImpl()
{
  if (bus_ && !objectB_)
  {
    objectB_ = std::make_shared<ObjectA2Impl>("ObjectA2", sen::VarMap {});
    bus_->add(objectB_);
  }
}

SEN_EXPORT_CLASS(ObjectA1Impl)
SEN_EXPORT_CLASS(ObjectA2Impl)

}  // namespace libA
