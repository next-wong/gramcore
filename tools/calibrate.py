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
