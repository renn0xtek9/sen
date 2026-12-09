// === lib_a.h =========================================================================================================
//                                               Sen Infrastructure
//                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
//                                    See the LICENSE.txt file for more information.
//                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
// =====================================================================================================================
#pragma once

#include "sen/core/base/compiler_macros.h"
#include "sen/core/obj/object_source.h"
#include "stl/lib_a.stl.h"

#include <cstdint>
#include <memory>

namespace libA
{

class ObjectA2Impl;

class ObjectA1Impl final: public ObjectA1Base
{
public:
  SEN_NOCOPY_NOMOVE(ObjectA1Impl)
  using ObjectA1Base::ObjectA1Base;
  ~ObjectA1Impl() override;

  [[nodiscard]] double getValueForTest() const noexcept { return value_; }

protected:
  void registered(sen::kernel::RegistrationApi& api) override;
  void doSomethingImpl() override;
  [[nodiscard]] double computeSomeValue(int input) const override;
  std::string findSomeItem(const std::string& input) override;
  void publishObjectBOnBusImpl() override;

private:
  std::string somePrivateString {};
  std::shared_ptr<sen::ObjectSource> bus_;
  std::shared_ptr<ObjectA2Impl> objectB_;
};

class ObjectA2Impl final: public ObjectA2Base
{
public:
  SEN_NOCOPY_NOMOVE(ObjectA2Impl)
  using ObjectA2Base::ObjectA2Base;
  ~ObjectA2Impl() override;

protected:
  void someFunctionImpl() override;

private:
  int32_t valueB_ = 0;
};

}  // namespace libA
