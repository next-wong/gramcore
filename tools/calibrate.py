#!/usr/bin/env python3
"""Compute mg-per-count calibration and optionally send it to the scale."""

import argparse
import sys
import time

import packet_codec as codec


def compute_scale_q16(raw1, mass1_g, raw2, mass2_g):
    delta_raw = raw2 - raw1
    delta_mg = (mass2_g - mass1_g) * 1000.0
    if delta_raw == 0:
        raise ValueError("The two calibration points have the same raw ADC value; cannot compute")
    q16 = int(round(delta_mg * 65536.0 / delta_raw))
    if q16 < 1000 or q16 > 2000000:
        raise ValueError(
            "Computed result {} is outside the reasonable range [1000, 2000000]; check the calibration points, polarity, or wiring".format(q16)
        )
    return q16


