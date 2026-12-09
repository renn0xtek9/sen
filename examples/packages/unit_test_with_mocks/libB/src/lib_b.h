// === lib_b.h =========================================================================================================
//                                               Sen Infrastructure
//                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
//                                    See the LICENSE.txt file for more information.
//                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
// =====================================================================================================================
#pragma once

#include "sen/core/base/compiler_macros.h"
#include "sen/core/obj/subscription.h"
#include "stl/lib_a.stl.h"
#include "stl/lib_b.stl.h"

#include <memory>

namespace libB
{

class ObjectB1Impl final: public ObjectB1Base
{
public:
  SEN_NOCOPY_NOMOVE(ObjectB1Impl)
  using ObjectB1Base::ObjectB1Base;
  ~ObjectB1Impl() override;

  [[nodiscard]] bool isActiveForTest() const { return isActiveImpl(); }

protected:
  void registered(sen::kernel::RegistrationApi& api) override;
  [[nodiscard]] bool isActiveImpl() const override;
  [[nodiscard]] i32 getSomeVarOfObjectAImpl() const override;

private:
  std::shared_ptr<sen::Subscription<libA::ObjectA1Interface>> objectA1_;
};

}  // namespace libB
