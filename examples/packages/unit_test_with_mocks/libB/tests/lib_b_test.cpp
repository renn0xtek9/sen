// === lib_b_test.cpp ==================================================================================================
//                                               Sen Infrastructure
//                   Released under the Apache License v2.0 (SPDX-License-Identifier Apache-2.0).
//                                    See the LICENSE.txt file for more information.
//                   © Airbus SAS, Airbus Helicopters, and Airbus Defence and Space SAU/GmbH/SAS.
// =====================================================================================================================
#include "lib_b.h"
#include "sen/kernel/test_kernel.h"
#include "stl/lib_b_test.stl.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

namespace libB::test
{

class ObjectB1TestFixture: public ::testing::Test
{
protected:
  ObjectB1TestFixture()
  {
    a1Mock_ = std::make_shared<libA::ObjectA1Mock>("ObjectA1Mock", sen::VarMap {});
    a2Mock_ = std::make_shared<libA::ObjectA2Mock>("ObjectA2Mock", sen::VarMap {});
    sut_ = std::make_shared<ObjectB1Impl>("ObjectB1", sen::VarMap {});

    component_.onInit(
      [&](sen::kernel::InitApi&& api)
      {
        source_ = api.getSource("test.case");
        source_->add(a1Mock_);
        source_->add(a2Mock_);
        source_->add(sut_);
        return sen::kernel::done();
      });

    component_.onRun([](sen::kernel::RunApi& api) { return api.execLoop(std::chrono::seconds(1), []() {}); });

    kernel_ = std::make_unique<sen::kernel::TestKernel>(&component_);
  }

  std::shared_ptr<libA::ObjectA1Mock> a1Mock_;
  std::shared_ptr<libA::ObjectA2Mock> a2Mock_;
  std::shared_ptr<libB::ObjectB1Impl> sut_;
  sen::kernel::TestComponent component_;
  std::shared_ptr<sen::ObjectSource> source_;
  std::unique_ptr<sen::kernel::TestKernel> kernel_;

  void TearDown() override
  {
    ::testing::Mock::VerifyAndClearExpectations(a1Mock_.get());
    ::testing::Mock::VerifyAndClearExpectations(a2Mock_.get());

    if (source_)
    {
      source_->remove(a1Mock_);
      source_->remove(a2Mock_);
      source_->remove(sut_);
      kernel_->step();
    }

    kernel_.reset();
    source_.reset();
    sut_.reset();
    a1Mock_.reset();
    a2Mock_.reset();
  }
};

TEST_F(ObjectB1TestFixture, DetectsObjectA1Mock)
{
  kernel_->step(2);
  EXPECT_TRUE(sut_->isActiveForTest());
}

TEST_F(ObjectB1TestFixture, MockReturnValuesOfGetters)
{
  kernel_->step(2);
  EXPECT_CALL(*a1Mock_, getSomeVar()).WillOnce(::testing::Return(3));

  i32 value = -1;
  bool completed = false;

  sut_->getSomeVarOfObjectA(sen::MethodCallback<i32>(sut_.get(),
                                                     [&](const auto&, const auto& result)
                                                     {
                                                       ASSERT_TRUE(result.isOk());
                                                       value = result.getValue();
                                                       completed = true;
                                                     }));

  kernel_->step(2);
  ASSERT_TRUE(completed);
  EXPECT_EQ(value, 3);
}

}  // namespace libB::test
