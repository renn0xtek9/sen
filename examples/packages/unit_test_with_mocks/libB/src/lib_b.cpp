// === lib_b.cpp =======================================================================================================
//                                               Sen Infrastructure
//                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
//                                    See the LICENSE.txt file for more information.
//                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
// =====================================================================================================================

#include "lib_b.h"

#include "sen/kernel/component_api.h"

#include <memory>

namespace libB
{

ObjectB1Impl::~ObjectB1Impl() = default;

void ObjectB1Impl::registered(sen::kernel::RegistrationApi& api)
{
  objectA1_ = api.selectAllFrom<libA::ObjectA1Interface>("test.case", [](const auto&) {});
}

[[nodiscard]] bool ObjectB1Impl::isActiveImpl() const { return objectA1_ && !objectA1_->list.getObjects().empty(); }

[[nodiscard]] i32 ObjectB1Impl::getSomeVarOfObjectAImpl() const
{
  if (objectA1_->list.getObjects().size() > 0)
  {
    return objectA1_->list.getObjects().front()->getSomeVar();
  }
  return -1;
}

SEN_EXPORT_CLASS(ObjectB1Impl)

}  // namespace libB
