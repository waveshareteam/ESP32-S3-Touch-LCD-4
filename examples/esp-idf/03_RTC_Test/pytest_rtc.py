# SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
# SPDX-License-Identifier: CC0-1.0

import pytest
from pytest_embedded import Dut


@pytest.mark.esp32s3
@pytest.mark.octal_psram
def test_rtc_alarm(dut: Dut) -> None:
    dut.expect_exact('RTC: Now_time is', timeout=20)
    dut.expect_exact('RTC: The alarm clock goes off (CH32 RTC_INT register=', timeout=10)
