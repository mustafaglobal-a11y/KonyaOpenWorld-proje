#!/usr/bin/env python3
"""Generate original placeholder WAV audio for Konya Open World using only Python's stdlib.

Run from repository root: python Scripts/generate_prototype_audio.py
"""
from __future__ import annotations
import math, random, struct, wave
from pathlib import Path

RATE = 44100
OUT = Path("Content/Audio/Generated")
random.seed(20261230)

def write_wav(name: str, samples: list[float]) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    peak = max((abs(x) for x in samples), default=1.0) or 1.0
    scale = min(0.92 / peak, 1.0)
    with wave.open(str(OUT / name), "wb") as wav:
        wav.setnchannels(1); wav.setsampwidth(2); wav.setframerate(RATE)
        wav.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, x*scale))*32767)) for x in samples))
    print(f"Created {OUT / name} ({len(samples)/RATE:.1f}s)")

def city_ambience():
    duration=18.0; n=int(RATE*duration); samples=[]; phases=[0.0]*3
    freqs=[54.0,81.0,108.0]; noise=0.0
    for i in range(n):
        t=i/RATE
        for k in range(3): phases[k]+=2*math.pi*freqs[k]/RATE
        noise=.985*noise+.015*random.uniform(-1,1)
        distant=.20*math.sin(phases[0])+.11*math.sin(phases[1])+.06*math.sin(phases[2])
        passing=0.0
        for center,width,pitch in [(3.8,1.8,72),(10.6,2.2,94),(15.1,1.4,63)]:
            a=math.exp(-((t-center)/width)**2)
            passing+=a*(.13*math.sin(2*math.pi*pitch*t)+.035*noise)
        samples.append((distant+.035*noise+passing)*.72)
    write_wav("city_ambience_prototype.wav",samples)

def footsteps():
    n=int(RATE*4.0); samples=[0.0]*n
    for step in range(6):
        start=int((.25+step*.58)*RATE); length=int(.16*RATE); noise=0.0
        for j in range(length):
            t=j/RATE; idx=start+j
            if idx>=n: break
            noise=.7*noise+.3*random.uniform(-1,1)
            samples[idx]+=math.exp(-t*28)*(.58*math.sin(2*math.pi*(82-28*t)*t)+.25*noise)
    write_wav("footsteps_concrete_prototype.wav",samples)

def engine_loop():
    n=int(RATE*5.0); samples=[]
    for i in range(n):
        t=i/RATE; rpm=46+4*math.sin(2*math.pi*.22*t)
        tone=sum((.22/h)*math.sin(2*math.pi*rpm*h*t) for h in range(1,6))
        samples.append(tone*(.78+.22*math.sin(2*math.pi*2.1*t))*.55)
    write_wav("vehicle_idle_loop_prototype.wav",samples)

def ui_confirm():
    n=int(RATE*.42); samples=[]
    for i in range(n):
        t=i/RATE; e=math.exp(-8*t); f=620+520*min(t/.42,1.0)
        samples.append(.38*e*(math.sin(2*math.pi*f*t)+.28*math.sin(2*math.pi*f*2*t)))
    write_wav("ui_confirm_prototype.wav",samples)

if __name__=="__main__":
    city_ambience(); footsteps(); engine_loop(); ui_confirm()
