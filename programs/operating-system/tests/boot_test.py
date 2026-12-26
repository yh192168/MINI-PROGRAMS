#!/usr/bin/env python3
"""Structure and simulate the keyboard/video interface of the BIOS monitor."""
from pathlib import Path
import sys
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import (
    UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS,
    UC_X86_REG_SP, UC_X86_REG_IP, UC_X86_REG_AX, UC_X86_REG_EFLAGS,
)

LOAD=0x7C00

def main(path):
    image=Path(path).read_bytes()
    assert len(image)==512
    assert image[510:512]==b"\x55\xaa"
    assert image[:2] != b"\x00\x00"
    emu=Uc(UC_ARCH_X86,UC_MODE_16)
    emu.mem_map(0,0x100000)
    emu.mem_write(LOAD,image)
    for r,v in ((UC_X86_REG_CS,0),(UC_X86_REG_DS,0x1234),
                (UC_X86_REG_ES,0x4321),(UC_X86_REG_SS,0x2000),
                (UC_X86_REG_SP,0x8000),(UC_X86_REG_IP,LOAD),
                (UC_X86_REG_EFLAGS,0x402)):
        emu.reg_write(r,v)
    keys=iter(map(ord,"hcr"))
    output=bytearray()
    state={"reboot":False,"clears":0}
    def intr(uc,num,_):
        if num==0x10:
            ax=uc.reg_read(UC_X86_REG_AX)
            ah=(ax>>8)&255;al=ax&255
            if ah==0x0e:
                output.append(al)
            elif ah==0x06:
                state["clears"]+=1
            else:
                raise AssertionError(f"unsupported INT10 AH={ah:02x}")
        elif num==0x16:
            try: key=next(keys)
            except StopIteration: key=ord('r')
            uc.reg_write(UC_X86_REG_AX,key)
        elif num==0x19:
            state["reboot"]=True
            uc.emu_stop()
        else:
            raise AssertionError(f"unexpected interrupt {num:#x}")
    emu.hook_add(UC_HOOK_INTR,intr)
    emu.emu_start(LOAD,0xFFFF,count=100000)
    assert state["reboot"]
    assert state["clears"]==1
    text=output.decode("ascii")
    assert "MINI-OS monitor v0.1" in text
    assert "H help  C clear  R reboot" in text
    print("BIOS monitor boot test passed: 512-byte image, H/C/R commands")

if __name__=="__main__":
    if len(sys.argv)!=2: raise SystemExit("usage: boot_test.py MONITOR.IMG")
    main(sys.argv[1])
