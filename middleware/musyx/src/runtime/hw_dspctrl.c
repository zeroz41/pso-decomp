#include <string.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSTime.h>
#include <musyx/runtime/musyx_internal.h>

extern "C" {

DSPstudioinfo dspStudio[8];

u32 dspARAMZeroBuffer;
u16 *dspCmdLastLoad;
u16 *dspCmdLastBase;
u16 dspCmdLastSize;
u16 *dspCmdCurBase;
u16 *dspCmdMaxPtr;
u16 *dspCmdPtr;
u16 dspCmdFirstSize;
u16 *dspCmdList;
u32 dspHRTFOn;
void *dspHrtfHistoryBuffer;
#define DSP_HRTF_HISTORY_SIZE 0x100
s32 *dspSurround;
void *dspITDBuffer;
DSPvoice *dspVoice;
SND_MESSAGE_CALLBACK salMessageCallback;


#pragma push
#pragma opt_common_subs on
#pragma bool off

u32 salInitDspCtrl(u8 numVoices, u8 numStudios, u32 defaultStudioDPL2) {
    u32 i;
    u32 j;
    uaddr itdPtr;

    salNumVoices = numVoices;
    salMaxStudioNum = numStudios;

    dspARAMZeroBuffer = aramGetZeroBuffer();
    if ((dspCmdList = (u16 *)salMalloc(1024 * sizeof(u16)))) {
        if ((dspSurround = (s32 *)salMalloc(160 * sizeof(s32)))) {
            memset(dspSurround, 0, 160 * sizeof(s32));
            DCFlushRange(dspSurround, 160 * sizeof(long));
            if ((dspVoice = (DSPvoice *)salMalloc(salNumVoices * sizeof(DSPvoice)))) {
                if ((dspITDBuffer = salMalloc(salNumVoices * DSP_ITD_BUFFER_SIZE))) {
                    DCInvalidateRange(dspITDBuffer, salNumVoices * DSP_ITD_BUFFER_SIZE);
                    itdPtr = (uaddr)dspITDBuffer;
                    for (i = 0; i < salNumVoices; ++i) {
                        dspVoice[i].state = 0;
                        dspVoice[i].postBreak = 0;
                        dspVoice[i].startupBreak = 0;
                        dspVoice[i].lastUpdate.pitch = 0xff;
                        dspVoice[i].lastUpdate.vol = 0xff;
                        dspVoice[i].lastUpdate.volA = 0xff;
                        dspVoice[i].lastUpdate.volB = 0xff;
                        dspVoice[i].pb = (_PB *)salMalloc(sizeof(_PB));
                        memset(dspVoice[i].pb, 0, sizeof(_PB));
                        dspVoice[i].patchData = salMalloc(0x80);
                        dspVoice[i].pb->currHi = (u16)((uaddr)dspVoice[i].pb >> 16);
                        dspVoice[i].pb->currLo = (u16)(uaddr)dspVoice[i].pb;
                        dspVoice[i].pb->update.dataHi = (u16)((uaddr)dspVoice[i].patchData >> 16);
                        dspVoice[i].pb->update.dataLo = ((u16)(uaddr)dspVoice[i].patchData);
                        dspVoice[i].pb->itd.bufferHi = ((u32)itdPtr >> 16);
                        dspVoice[i].pb->itd.bufferLo = ((u16)itdPtr);
                        dspVoice[i].itdBuffer = (void *)itdPtr;
                        itdPtr += DSP_ITD_BUFFER_SIZE;
                        dspVoice[i].virtualSampleID = 0xFFFFFFFF;
                        DCStoreRangeNoSync(dspVoice[i].pb, sizeof(_PB));
                        for (j = 0; j < 5; ++j) {
                            dspVoice[i].changed[j] = 0;
                        }
                    }

                    for (i = 0; i < salMaxStudioNum; ++i) {
                        dspStudio[i].state = 0;
                        if (!(dspStudio[i].spb = (_SPB *)salMalloc(sizeof(_SPB)))) {
                            return 0;
                        }

                        // the studio's eight mix buffers: main[2], auxA[3], auxB[3]
                        if (!(dspStudio[i].main[0] = (s32 *)salMalloc(8 * DSP_STUDIO_BUFFER_SIZE))) {
                            return 0;
                        }

                        memset(dspStudio[i].main[0], 0, 8 * DSP_STUDIO_BUFFER_SIZE);
                        DCFlushRangeNoSync(dspStudio[i].main[0], 8 * DSP_STUDIO_BUFFER_SIZE);
                        dspStudio[i].main[1] = dspStudio[i].main[0] + 0x1e0;
                        dspStudio[i].auxA[0] = dspStudio[i].main[1] + 0x1e0;
                        dspStudio[i].auxA[1] = dspStudio[i].auxA[0] + 0x1e0;
                        dspStudio[i].auxA[2] = dspStudio[i].auxA[1] + 0x1e0;
                        dspStudio[i].auxB[0] = dspStudio[i].auxA[2] + 0x1e0;
                        dspStudio[i].auxB[1] = dspStudio[i].auxB[0] + 0x1e0;
                        dspStudio[i].auxB[2] = dspStudio[i].auxB[1] + 0x1e0;
                        memset(dspStudio[i].spb, 0, sizeof(_SPB));
                        dspStudio[i].hostDPopSum.l = dspStudio[i].hostDPopSum.r = dspStudio[i].hostDPopSum.s = 0;
                        dspStudio[i].hostDPopSum.lA = dspStudio[i].hostDPopSum.rA = dspStudio[i].hostDPopSum.sA = 0;
                        dspStudio[i].hostDPopSum.lB = dspStudio[i].hostDPopSum.rB = dspStudio[i].hostDPopSum.sB = 0;
                        DCFlushRangeNoSync(dspStudio[i].spb, sizeof(_SPB));
                    }
                    salActivateStudio(0, 1, defaultStudioDPL2 ? SND_STUDIO_TYPE_DPL2 : SND_STUDIO_TYPE_STD);
                    if (!(dspHrtfHistoryBuffer = salMalloc(DSP_HRTF_HISTORY_SIZE))) {
                        return 0;
                    }

                    salInitHRTFBuffer();
                    return 1;
                }
            }
        }
    }

    return 0;
}

#pragma pop

void salInitHRTFBuffer(void) {
    memset(dspHrtfHistoryBuffer, 0, DSP_HRTF_HISTORY_SIZE);
    DCFlushRangeNoSync(dspHrtfHistoryBuffer, DSP_HRTF_HISTORY_SIZE);
}

#pragma push
#pragma opt_common_subs on
#pragma bool off

void salActivateStudio(u8 studio, u32 isMaster, SND_STUDIO_TYPE type) {
    memset(dspStudio[studio].main[0], 0, 8 * DSP_STUDIO_BUFFER_SIZE);
    DCFlushRangeNoSync(dspStudio[studio].main[0], 8 * DSP_STUDIO_BUFFER_SIZE);
    memset(dspStudio[studio].spb, 0, sizeof(_SPB));
    dspStudio[studio].hostDPopSum.l = dspStudio[studio].hostDPopSum.r =
        dspStudio[studio].hostDPopSum.s = 0;
    dspStudio[studio].hostDPopSum.lA = dspStudio[studio].hostDPopSum.rA =
        dspStudio[studio].hostDPopSum.sA = 0;
    dspStudio[studio].hostDPopSum.lB = dspStudio[studio].hostDPopSum.rB =
        dspStudio[studio].hostDPopSum.sB = 0;
    DCFlushRangeNoSync(dspStudio[studio].spb, sizeof(_SPB));
    memset(dspStudio[studio].auxA[0], 0, DSP_STUDIO_BUFFER_SIZE);
    DCFlushRangeNoSync(dspStudio[studio].auxA[0], DSP_STUDIO_BUFFER_SIZE);
    memset(dspStudio[studio].auxB[0], 0, DSP_STUDIO_BUFFER_SIZE);
    DCFlushRangeNoSync(dspStudio[studio].auxB[0], DSP_STUDIO_BUFFER_SIZE);
    dspStudio[studio].voiceRoot = NULL;
    dspStudio[studio].alienVoiceRoot = NULL;
    dspStudio[studio].state = 1;
    dspStudio[studio].isMaster = isMaster;
    dspStudio[studio].numInputs = 0;
    dspStudio[studio].type = type;
    dspStudio[studio].auxAHandler = dspStudio[studio].auxBHandler = NULL;
}

#pragma pop

void salDeactivateStudio(u8 i) {
    dspStudio[i].state = 0;
}

#pragma push
#pragma opt_common_subs on
#pragma bool off

u32 salCheckVolErrorAndResetDelta(u16 *dsp_vol, u16 *dsp_delta, u16 *last_vol, u16 targetVol,
                         u16 *resetFlags, u16 resetMask) {
    s16 d;
    s16 x;

    if (targetVol != *last_vol) {
        d = (s16)targetVol - (s16)*last_vol;
        if (d >= 32 && d < 160) {
            x = d >> 5;
            if (x < 5) {
                resetFlags[x] |= resetMask;
            }

            *dsp_delta = 1;
            *last_vol += (x << 5);
            return 1;
        }

        if (-32 >= d && -160 < d) {
            x = -d >> 5;
            if (x < 5) {
                resetFlags[x] |= resetMask;
            }
            *dsp_delta = 0xFFFF;
            *last_vol -= x << 5;
            return 1;
        }

        if (targetVol == 0 && d > -32) {
            *dsp_vol = *last_vol = 0;
        }
    }

    *dsp_delta = 0;
    return 0;
}

#pragma pop

#pragma push
#pragma opt_common_subs on
#pragma bool off
#pragma dont_inline off
#pragma inline_depth(4)

static inline void AddDpop(s32 *sum, s16 delta) {
    *sum += (int)delta;
    *sum = (*sum > 0x7fffff) ? 0x7fffff : (*sum < -0x7fffff ? -0x7fffff : *sum);
}

void HandleDepopVoice(DSPstudioinfo *stp, DSPvoice *dsp_vptr) {
    _PB *pb;
    dsp_vptr->postBreak = 0;
    dsp_vptr->pb->state = 0;
    pb = dsp_vptr->pb;

    AddDpop(&stp->hostDPopSum.l, pb->dpop.aL);
    AddDpop(&stp->hostDPopSum.r, pb->dpop.aR);

    if ((pb->mixerCtrl & 0x04) != 0) {
        AddDpop(&stp->hostDPopSum.s, pb->dpop.aS);
    }

    if ((pb->mixerCtrl & 0x01) != 0) {
        AddDpop(&stp->hostDPopSum.lA, pb->dpop.aAuxAL);
        AddDpop(&stp->hostDPopSum.rA, pb->dpop.aAuxAR);

        if ((pb->mixerCtrl & 0x14) != 0) {
            AddDpop(&stp->hostDPopSum.sA, pb->dpop.aAuxAS);
        }
    }

    if ((pb->mixerCtrl & 0x12) != 0) {
        AddDpop(&stp->hostDPopSum.lB, pb->dpop.aAuxBL);
        AddDpop(&stp->hostDPopSum.rB, pb->dpop.aAuxBR);

        if ((pb->mixerCtrl & 0x4) != 0) {
            AddDpop(&stp->hostDPopSum.sB, pb->dpop.aAuxBS);
        }
    }
}

#pragma pop

void SortVoices(DSPvoice **v, s32 left, s32 right) {
    DSPvoice **pm;
    s32 i;
    s32 last;
    DSPvoice *t;
    DSPvoice *e;
    DSPvoice **pl;
    DSPvoice **pi;

    if (left >= right) {
        return;
    }
    pl = &v[left];
    pm = &v[(left + right) / 2];
    t = *pl;
    *pl = *pm;
    *pm = t;
    last = left;
    for (i = left + 1; i <= right; i++) {
        e = v[i];
        if (e->prio < (*pl)->prio) {
            last++;
            t = v[last];
            v[last] = e;
            v[i] = t;
        }
    }
    pm = &v[last];
    t = *pl;
    *pl = *pm;
    *pm = t;
    SortVoices(v, left, last - 1);
    SortVoices(v, last + 1, right);
}

const u16 dspMixerCycles[32] = {
    1470, 2940, 2940, 4410, 2230, 4460, 4460, 6690, 2470, 4940, 4940, 7410, 3735, 7470, 7470, 11205,
    2940, 3386, 2940, 3386, 2940, 3386, 2940, 3386, 4940, 5687, 4940, 5687, 4940, 5687, 4940, 5687,
};
const u16 pbOffsets[9] = {10, 12, 24, 14, 16, 26, 18, 20, 22};
u16 dspSRCCycles[3][3] = {
    {2990, 2990, 1115},
    {3300, 3300, 1115},
    {3700, 3700, 1115},
};


#pragma push
#pragma opt_common_subs on
#pragma bool off
#pragma dont_inline off
#pragma inline_depth(4)

static inline void sal_setup_dspvol(u16 *dsp_delta, u16 *last_vol, u16 vol) {
  *dsp_delta = ((s16)vol - (s16)*last_vol) / 160;
  *last_vol += (s16)*dsp_delta * 160;
}
static inline void sal_update_hostplayinfo(DSPvoice *dsp_vptr) {
  u32 old_lo;
  u32 pitch;
  if (dsp_vptr->smp_info.loopLength != 0) {
    return;
  }
  if (dsp_vptr->pb->srcSelect != 2) {
    pitch = dsp_vptr->playInfo.pitch << 5;
  } else {
    pitch = 0x200000;
  }
  old_lo = dsp_vptr->playInfo.posLo;
  dsp_vptr->playInfo.posLo += pitch * 0x10000;
  if (old_lo > dsp_vptr->playInfo.posLo) {
    dsp_vptr->playInfo.posHi += (pitch >> 16) + 1;
  } else {
    dsp_vptr->playInfo.posHi += (pitch >> 16);
  }
}
static inline void DoDepopFade(s32 *dspStart, s16 *dspDelta, s32 *hostSum) {
  if (*hostSum <= -160) {
    *dspDelta = (*hostSum <= -3200) ? 0x14 : (s16)(-*hostSum / 160);
  } else if (*hostSum >= 160) {
    *dspDelta = (*hostSum >= 3200) ? -0x14 : (s16)(-*hostSum / 160);
  } else {
    *dspDelta = 0;
  }
  *dspStart = *hostSum;
  *hostSum += *dspDelta * 160;
}

void salBuildCommandList(s16 *dest, u32 nsDelay) {
  static DSPvoice *voices[64];
  u16 size;
  u8 s;
  u8 mix_start;
  u8 st;
  u8 st1;
  u8 getAuxFrame;
  u16 rampResetOffsetFlags[5];
  DSPvoice *dsp_vptr;
  DSPvoice *next_dsp_vptr;
  u32 tmp_addr;
  u32 addr;
  u32 base;
  u32 in;
  u32 voiceNum;
  u32 cyclesUsed;
  u16 *pptr;
  u16 *pend;
  u16 adsr_start;
  u16 adsr_delta;
  u16 old_adsr_delta;
  s32 current_delta;
  s32 v;
  _PB *pb;
  _PB *last_pb;
  u32 VoiceDone;
  u32 needsDelta;
  u32 newVoice;
  _SPB *spb;
  DSPstudioinfo *stp;
  u32 procVoiceFlag;
  u32 offset;
  u32 endAddr;
  u32 loopAddr;
  u32 zeroAddr;
  dspCmdCurBase = dspCmdPtr = dspCmdList;
  dspCmdMaxPtr = dspCmdPtr + 0xC0;
  dspCmdLastLoad = 0;
  if (nsDelay < 200) {
    cyclesUsed = 10430;
  } else {
    cyclesUsed = ((nsDelay - 200) * ((__OSBusClock / 400) / 5000)) + 10430;
  }
  if (dspHRTFOn != 0) {
    cyclesUsed += 45000;
  }
  rampResetOffsetFlags[0] = 0;
  for (st = 0; st < salMaxStudioNum; st++) {
    if (dspStudio[st].state == 1) {
      stp = &dspStudio[st];
      for (dsp_vptr = stp->voiceRoot; dsp_vptr; dsp_vptr = next_dsp_vptr) {
        next_dsp_vptr = dsp_vptr->next;
        if ((dsp_vptr->postBreak != 0) || ((dsp_vptr->changed[0] & 0x20) != 0)) {
          HandleDepopVoice(stp, dsp_vptr);
          if (dsp_vptr->virtualSampleID != -1) {
            salSynthSendMessage(dsp_vptr, 3);
          }
          if ((dsp_vptr->state != 1) || (dsp_vptr->startupBreak != 0)) {
            salDeactivateVoice(dsp_vptr);
            dsp_vptr->startupBreak = 0;
          }
        }
      }
      dsp_vptr = stp->alienVoiceRoot;
      while (dsp_vptr) {
        HandleDepopVoice(stp, dsp_vptr);
        dsp_vptr = dsp_vptr->nextAlien;
      }
      stp->alienVoiceRoot = 0;
      if ((dspCmdPtr + 3) > (dspCmdMaxPtr - 4)) {
        dspCmdPtr[0] = 13;
        dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
        dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
        size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
        if (dspCmdLastLoad) {
          dspCmdLastLoad[3] = size;
          DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
        } else {
          dspCmdFirstSize = size;
        }
        dspCmdLastLoad = dspCmdPtr;
        dspCmdLastSize = size;
        dspCmdLastBase = dspCmdCurBase;
        dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
        dspCmdMaxPtr = dspCmdPtr + 0xC0;
      }
      dspCmdPtr[0] = 0;
      dspCmdPtr[1] = (u16)((uaddr)stp->spb >> 16);
      dspCmdPtr[2] = (u16)(uaddr)stp->spb;
      dspCmdPtr += 3;
      cyclesUsed += 0x2C62;
      for (in = 0; in < stp->numInputs; in++) {
        if ((dspCmdPtr + 6) > (dspCmdMaxPtr - 4)) {
          dspCmdPtr[0] = 0xD;
          dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
          dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
          size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
          if (dspCmdLastLoad) {
            dspCmdLastLoad[3] = size;
            DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
          } else {
            dspCmdFirstSize = size;
          }
          dspCmdLastLoad = dspCmdPtr;
          dspCmdLastSize = size;
          dspCmdLastBase = dspCmdCurBase;
          dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
          dspCmdMaxPtr = dspCmdPtr + 0xC0;
        }
        dspCmdPtr[0] = 1;
        dspCmdPtr[1] = (u16)((uaddr)dspStudio[stp->in[in].studio].main[salFrame ^ 1] >> 16);
        dspCmdPtr[2] = (u16)(uaddr)dspStudio[stp->in[in].studio].main[salFrame ^ 1];
        dspCmdPtr[3] = stp->in[in].vol;
        dspCmdPtr[4] = stp->in[in].volA;
        dspCmdPtr[5] = stp->in[in].volB;
        dspCmdPtr += 6;
        cyclesUsed += 0x294D;
      }
      last_pb = 0;
      for (v = 0, dsp_vptr = stp->voiceRoot; dsp_vptr;
           v++, dsp_vptr = dsp_vptr->next) {
        voices[v] = dsp_vptr;
      }
      voiceNum = (int)v;
      SortVoices(voices, 0, voiceNum - 1);
      procVoiceFlag = 0;
      for (v = voiceNum; v > 0; v--) {
        dsp_vptr = voices[v - 1];
        if (dsp_vptr->state != 0) {
          u8 i;
          pb = dsp_vptr->pb;
          for (s = 1; s < 5; s++) {
            rampResetOffsetFlags[s] = 0;
          }
          if (dsp_vptr->state == 1) {
            dsp_vptr->virtualSampleID = -1;
            dsp_vptr->pb->ve.currentDelta = 0x8000;
            if (adsrSetup(&dsp_vptr->adsr) != 0) {
              salSynthSendMessage(dsp_vptr, 0);
              salDeactivateVoice(dsp_vptr);
              continue;
            }
            dsp_vptr->virtualSampleID = -1;
            switch (dsp_vptr->smp_info.compType) {
            case 5:
              dsp_vptr->vSampleInfo.loopBufferLength = 0;
              dsp_vptr->virtualSampleID =
                  salSynthSendMessage(dsp_vptr, 2);
              if (dsp_vptr->vSampleInfo.loopBufferLength == 0) {
                salSynthSendMessage(dsp_vptr, 1);
                salDeactivateVoice(dsp_vptr);
                continue;
              }
              break;
            }
            pb->src.currentAddressFrac = 0;
            pb->src.last_samples[0] = 0;
            pb->src.last_samples[1] = 0;
            pb->src.last_samples[2] = 0;
            pb->src.last_samples[3] = 0;
            if ((dsp_vptr->flags & 0x80000000) != 0) {
              memset(dsp_vptr->itdBuffer, 0, DSP_ITD_BUFFER_SIZE);
              DCFlushRange(dsp_vptr->itdBuffer, DSP_ITD_BUFFER_SIZE);
              pb->itd.targetShiftL = dsp_vptr->itdShiftL;
              pb->itd.shiftL = dsp_vptr->itdShiftL;
              pb->itd.targetShiftR = dsp_vptr->itdShiftR;
              pb->itd.shiftR = dsp_vptr->itdShiftR;
              pb->itd.flag = 1;
            } else {
              pb->itd.flag = 0;
            }
            switch (dsp_vptr->smp_info.compType) {
            case 0:
            case 4:
            case 5: {
              SNDADPCMinfo *adpcmInfo;
              u8 i;
              pb->addr.format = 0;
              pb->adpcm.gain = 0;
              adpcmInfo = (SNDADPCMinfo *)dsp_vptr->smp_info.extraData;
              pb->adpcm.yn2 = 0;
              pb->adpcm.yn1 = 0;
              pb->adpcm.pred_scale = adpcmInfo->initialPS;
              for (i = 0; i < 8; i++) {
                pb->adpcm.a[i][0] = adpcmInfo->coefTab[i][0];
                pb->adpcm.a[i][1] = adpcmInfo->coefTab[i][1];
              }
              addr = (base = dsp_vptr->smp_info.addr * 2) + 2;
              dsp_vptr->playInfo.posHi = dsp_vptr->playInfo.posLo = 0;
              if ((dsp_vptr->smp_info.compType == 4) ||
                  (dsp_vptr->smp_info.compType == 5)) {
                pb->loopType = 1;
              } else {
                pb->adpcmLoop.loop_yn2 = adpcmInfo->loopY0;
                pb->adpcmLoop.loop_yn1 = adpcmInfo->loopY1;
                pb->adpcmLoop.loop_pred_scale = adpcmInfo->loopPS;
                pb->loopType = 0;
              }
            } break;
            case 1: {
              DSPADPCMplusInfo *adpcmInfo;
              u8 i;
              pb->addr.format = 0;
              pb->adpcm.gain = 0;
              offset = (dsp_vptr->smp_info.offset + 0xD) / 14;
              adpcmInfo = (DSPADPCMplusInfo *)dsp_vptr->smp_info.extraData;
              pb->adpcm.yn2 = adpcmInfo->blk[offset].Y0;
              pb->adpcm.yn1 = adpcmInfo->blk[offset].Y1;
              pb->adpcm.pred_scale = adpcmInfo->blk[offset].PS;
              pb->adpcmLoop.loop_yn2 = adpcmInfo->loopY0;
              pb->adpcmLoop.loop_yn1 = adpcmInfo->loopY1;
              pb->adpcmLoop.loop_pred_scale = adpcmInfo->loopPS;
              for (i = 0; i < 8; i++) {
                pb->adpcm.a[i][0] = adpcmInfo->coefTab[i][0];
                pb->adpcm.a[i][1] = adpcmInfo->coefTab[i][1];
              }
              addr = (base = dsp_vptr->smp_info.addr * 2) + offset * 16 + 2;
              dsp_vptr->playInfo.posHi = offset * 0xE;
              dsp_vptr->playInfo.posLo = 0;
            } break;
            case 3: {
              u8 i;
              pb->addr.format = 0x19;
              pb->adpcm.gain = 0x100;
              for (i = 0; i < 8; i++) {
                pb->adpcm.a[i][0] = 0;
                pb->adpcm.a[i][1] = 0;
              }
              addr = (u32)dsp_vptr->smp_info.offset + (base = dsp_vptr->smp_info.addr);
              dsp_vptr->playInfo.posHi = dsp_vptr->smp_info.offset;
              dsp_vptr->playInfo.posLo = 0;
            } break;
            case 2:
            {
              u8 i;
              pb->addr.format = 0xA;
              pb->adpcm.gain = 0x800;
              for (i = 0; i < 8; i++) {
                pb->adpcm.a[i][0] = 0;
                pb->adpcm.a[i][1] = 0;
              }
              addr = dsp_vptr->smp_info.offset + (base = dsp_vptr->smp_info.addr >> 1);
              dsp_vptr->playInfo.posHi = dsp_vptr->smp_info.offset;
              dsp_vptr->playInfo.posLo = 0;
            } break;
            default:
              ;
              break;
            }
            pb->addr.currentAddressHi = addr >> 0x10;
            pb->addr.currentAddressLo = addr;
            dsp_vptr->currentAddr = addr;
            if (dsp_vptr->smp_info.loopLength != 0) {
              pb->addr.loopFlag = 1;
              switch (dsp_vptr->smp_info.compType) {
              case 0:
              case 1:
              case 4: {
                u32 bn;
                u32 bo;
                bn = dsp_vptr->smp_info.loop / 14;
                bo = dsp_vptr->smp_info.loop - (bn * 0xE);
                loopAddr = base + bn * 16 + 2 + bo;
                endAddr = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
                bn = endAddr / 14;
                bo = endAddr - (bn * 0xE);
                endAddr = base + bn * 16 + 2 + bo;
              } break;
              case 5: {
                u32 bn;
                u32 bo;
                loopAddr = (dsp_vptr->vSampleInfo.loopBufferAddr * 2) + 2;
                endAddr = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
                bn = endAddr / 14;
                bo = endAddr - (bn * 0xE);
                endAddr = base + bn * 16 + 2 + bo;
                dsp_vptr->vSampleInfo.inLoopBuffer = 0;
              } break;
              case 2:
              case 3:
              default:
                loopAddr = base + dsp_vptr->smp_info.loop;
                endAddr = base + dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
                break;
              }
              pb->addr.loopAddressHi = loopAddr >> 16;
              pb->addr.loopAddressLo = loopAddr;
              pb->addr.endAddressHi = endAddr >> 16;
              pb->addr.endAddressLo = endAddr;
              pb->streamLoopCnt = 0;
            } else {
              pb->addr.loopFlag = 0;
              switch (dsp_vptr->smp_info.compType) {
              case 0:
              case 1:
              case 4:
              case 5: {
                u32 bn;
                u32 bo;
                bn = dsp_vptr->smp_info.length / 14;
                bo = dsp_vptr->smp_info.length - (bn * 0xE);
                tmp_addr = base + bn * 16 + 2 + bo;
                zeroAddr = (dspARAMZeroBuffer * 2) + 2;
              } break;
              case 3:
                tmp_addr = base + dsp_vptr->smp_info.length;
                zeroAddr = dspARAMZeroBuffer;
                break;
              case 2:
                tmp_addr = base + dsp_vptr->smp_info.length;
                zeroAddr = dspARAMZeroBuffer >> 1;
                break;
              }
              pb->addr.loopAddressHi = zeroAddr >> 16;
              pb->addr.loopAddressLo = zeroAddr;
              pb->addr.endAddressHi = tmp_addr >> 16;
              pb->addr.endAddressLo = tmp_addr;
            }
            pb->srcSelect = dsp_vptr->srcTypeSelect;
            pb->coefSelect = dsp_vptr->srcCoefSelect;
            pb->state =
                (mix_start = dsp_vptr->singleOffset) ? 0 : 1;
            pb->mix.vL = dsp_vptr->lastVolL = dsp_vptr->volL;
            pb->mix.vR = dsp_vptr->lastVolR = dsp_vptr->volR;
            pb->mix.vS = dsp_vptr->lastVolS = dsp_vptr->volS;
            pb->mix.vAuxAL = dsp_vptr->lastVolLa = dsp_vptr->volLa;
            pb->mix.vAuxAR = dsp_vptr->lastVolRa = dsp_vptr->volRa;
            pb->mix.vAuxAS = dsp_vptr->lastVolSa = dsp_vptr->volSa;
            pb->mixerCtrl = (pb->mix.vAuxAS | (pb->mix.vAuxAL | pb->mix.vAuxAR)) != 0 ? 1 : 0;
            pb->mix.vAuxBL = dsp_vptr->lastVolLb = dsp_vptr->volLb;
            pb->mix.vAuxBR = dsp_vptr->lastVolRb = dsp_vptr->volRb;
            pb->mix.vAuxBS = dsp_vptr->lastVolSb = dsp_vptr->volSb;
            pb->mix.vDeltaL = 0;
            pb->mix.vDeltaR = 0;
            pb->mix.vDeltaS = 0;
            pb->mix.vDeltaAuxAL = 0;
            pb->mix.vDeltaAuxAR = 0;
            pb->mix.vDeltaAuxAS = 0;
            pb->mix.vDeltaAuxBL = 0;
            pb->mix.vDeltaAuxBR = 0;
            pb->mix.vDeltaAuxBS = 0;
            if (stp->type == SND_STUDIO_TYPE_STD) {
              if ((pb->mix.vAuxBS | (pb->mix.vAuxBL | pb->mix.vAuxBR)) != 0) {
                pb->mixerCtrl |= 2;
              }
              if ((pb->mix.vAuxBS | (pb->mix.vS | pb->mix.vAuxAS)) != 0) {
                pb->mixerCtrl |= 4;
              }
            } else if ((pb->mix.vAuxAS | (pb->mix.vAuxBL | pb->mix.vAuxBR)) != 0) {
              pb->mixerCtrl |= 0x10;
            }
            dsp_vptr->state = 2;
            newVoice = 1;
          } else {
            if ((dsp_vptr->smp_info.compType == 4) ||
                (dsp_vptr->smp_info.compType == 5)) {
              pb->adpcmLoop.loop_pred_scale = dsp_vptr->streamLoopPS;
              if ((dsp_vptr->smp_info.compType == 5) &&
                  (dsp_vptr->vSampleInfo.inLoopBuffer == 0) && (pb->streamLoopCnt != 0)) {
                u32 bn;
                u32 bo;
                bn = (dsp_vptr->vSampleInfo.loopBufferLength - 1) / 14;
                bo = (dsp_vptr->vSampleInfo.loopBufferLength - 1) - (bn * 14);
                tmp_addr = (dsp_vptr->vSampleInfo.loopBufferAddr * 2) + bn * 16 + 2 + bo;
                dsp_vptr->smp_info.addr = dsp_vptr->vSampleInfo.loopBufferAddr;
                pb->addr.endAddressHi = tmp_addr >> 0x10;
                pb->addr.endAddressLo = tmp_addr;
                dsp_vptr->vSampleInfo.inLoopBuffer = 1;
              }
            }
            if ((dsp_vptr->smp_info.loopLength == 0) &&
                (dsp_vptr->playInfo.posHi >= dsp_vptr->smp_info.length)) {
              salSynthSendMessage(dsp_vptr, 0);
              salDeactivateVoice(dsp_vptr);
              continue;
            }
            if (((dsp_vptr->changed[0] & 0x10) != 0) && (adsrSetup(&dsp_vptr->adsr) != 0)) {
              salSynthSendMessage(dsp_vptr, 0);
              salDeactivateVoice(dsp_vptr);
              continue;
            }
            if ((dsp_vptr->changed[0] & 1) != 0) {
              sal_setup_dspvol(&pb->mix.vDeltaL, &dsp_vptr->lastVolL, dsp_vptr->volL);
              sal_setup_dspvol(&pb->mix.vDeltaR, &dsp_vptr->lastVolR, dsp_vptr->volR);
              sal_setup_dspvol(&pb->mix.vDeltaS, &dsp_vptr->lastVolS, dsp_vptr->volS);
              needsDelta = 1;
            } else {
              needsDelta =
                  salCheckVolErrorAndResetDelta(&pb->mix.vL, &pb->mix.vDeltaL, &dsp_vptr->lastVolL,
                                                dsp_vptr->volL, rampResetOffsetFlags, 1);
              needsDelta |=
                  salCheckVolErrorAndResetDelta(&pb->mix.vR, &pb->mix.vDeltaR, &dsp_vptr->lastVolR,
                                                dsp_vptr->volR, rampResetOffsetFlags, 2);
              needsDelta |=
                  salCheckVolErrorAndResetDelta(&pb->mix.vS, &pb->mix.vDeltaS, &dsp_vptr->lastVolS,
                                                dsp_vptr->volS, rampResetOffsetFlags, 4);
            }
            if ((dsp_vptr->changed[0] & 2) != 0) {
              sal_setup_dspvol(&pb->mix.vDeltaAuxAL, &dsp_vptr->lastVolLa, dsp_vptr->volLa);
              sal_setup_dspvol(&pb->mix.vDeltaAuxAR, &dsp_vptr->lastVolRa, dsp_vptr->volRa);
              sal_setup_dspvol(&pb->mix.vDeltaAuxAS, &dsp_vptr->lastVolSa, dsp_vptr->volSa);
              if ((pb->mix.vDeltaAuxAS | (pb->mix.vDeltaAuxAL | pb->mix.vDeltaAuxAR)) != 0) {
                pb->mixerCtrl |= 1;
                needsDelta = 1;
              } else if ((pb->mix.vAuxAS | (pb->mix.vAuxAL | pb->mix.vAuxAR)) != 0) {
                pb->mixerCtrl |= 1;
              } else {
                pb->mixerCtrl &= ~1;
              }
            }
            else if ((pb->mixerCtrl & 1) != 0) {
              u32 localNeedsDelta;
              localNeedsDelta = salCheckVolErrorAndResetDelta(&pb->mix.vAuxAL, &pb->mix.vDeltaAuxAL,
                                                              &dsp_vptr->lastVolLa, dsp_vptr->volLa,
                                                              rampResetOffsetFlags, 8);
              localNeedsDelta |= salCheckVolErrorAndResetDelta(&pb->mix.vAuxAR, &pb->mix.vDeltaAuxAR,
                                                               &dsp_vptr->lastVolRa, dsp_vptr->volRa,
                                                               rampResetOffsetFlags, 0x10);
              localNeedsDelta |= salCheckVolErrorAndResetDelta(&pb->mix.vAuxAS, &pb->mix.vDeltaAuxAS,
                                                               &dsp_vptr->lastVolSa, dsp_vptr->volSa,
                                                               rampResetOffsetFlags, 0x20);
              if ((localNeedsDelta | (pb->mix.vAuxAS | (pb->mix.vAuxAL | pb->mix.vAuxAR))) == 0) {
                pb->mixerCtrl &= ~1;
              } else {
                needsDelta = 1;
              }
            } else {
              pb->mix.vDeltaAuxAL = 0;
              pb->mix.vDeltaAuxAR = 0;
              pb->mix.vDeltaAuxAS = 0;
            }
            if ((dsp_vptr->changed[0] & 4) != 0) {
              if (stp->type == SND_STUDIO_TYPE_STD) {
                sal_setup_dspvol(&pb->mix.vDeltaAuxBL, &dsp_vptr->lastVolLb, dsp_vptr->volLb);
                sal_setup_dspvol(&pb->mix.vDeltaAuxBR, &dsp_vptr->lastVolRb, dsp_vptr->volRb);
                sal_setup_dspvol(&pb->mix.vDeltaAuxBS, &dsp_vptr->lastVolSb, dsp_vptr->volSb);
                if ((pb->mix.vDeltaAuxBS | (pb->mix.vDeltaAuxBL | pb->mix.vDeltaAuxBR)) != 0) {
                  pb->mixerCtrl |= 2;
                  needsDelta = 1;
                } else if ((pb->mix.vAuxBS | (pb->mix.vAuxBL | pb->mix.vAuxBR)) != 0) {
                  pb->mixerCtrl |= 2;
                } else {
                  pb->mixerCtrl &= ~2;
                }
              } else {
                sal_setup_dspvol(&pb->mix.vDeltaAuxBL, &dsp_vptr->lastVolLb, dsp_vptr->volLb);
                sal_setup_dspvol(&pb->mix.vDeltaAuxBR, &dsp_vptr->lastVolRb, dsp_vptr->volRb);
                if ((pb->mix.vDeltaAuxBL | pb->mix.vDeltaAuxBR) != 0) {
                  pb->mixerCtrl |= 0x10;
                  needsDelta = 1;
                } else if ((pb->mix.vAuxBL | pb->mix.vAuxBR) != 0) {
                  pb->mixerCtrl |= 0x10;
                } else {
                  pb->mixerCtrl &= ~0x10;
                }
              }
            } else if (stp->type == SND_STUDIO_TYPE_STD) {
              if ((pb->mixerCtrl & (0x020000 <= ((2 << 16) | (0 << 8) | (0)) ? 2 : 0x600)) != 0) {
                u32 localNeedsDelta;
                localNeedsDelta = salCheckVolErrorAndResetDelta(&pb->mix.vAuxBL, &pb->mix.vDeltaAuxBL,
                                                                &dsp_vptr->lastVolLb, dsp_vptr->volLb,
                                                                rampResetOffsetFlags, 0x40);
                localNeedsDelta |= salCheckVolErrorAndResetDelta(
                    &pb->mix.vAuxBR, &pb->mix.vDeltaAuxBR, &dsp_vptr->lastVolRb, dsp_vptr->volRb,
                    rampResetOffsetFlags, 0x80);
                localNeedsDelta |= salCheckVolErrorAndResetDelta(
                    &pb->mix.vAuxBS, &pb->mix.vDeltaAuxBS, &dsp_vptr->lastVolSb, dsp_vptr->volSb,
                    rampResetOffsetFlags, 0x100);
                if ((localNeedsDelta | (pb->mix.vAuxBS | (pb->mix.vAuxBL | pb->mix.vAuxBR))) == 0) {
                  pb->mixerCtrl &= ~2;
                } else {
                  needsDelta = 1;
                }
              } else {
                pb->mix.vDeltaAuxBL = 0;
                pb->mix.vDeltaAuxBR = 0;
                pb->mix.vDeltaAuxBS = 0;
              }
            } else if ((pb->mixerCtrl &
                        (0x020000 <= ((2 << 16) | (0 << 8) | (0)) ? 0x10 : 0x4600)) != 0) {
              u32 localNeedsDelta;
              localNeedsDelta = salCheckVolErrorAndResetDelta(&pb->mix.vAuxBL, &pb->mix.vDeltaAuxBL,
                                                              &dsp_vptr->lastVolLb, dsp_vptr->volLb,
                                                              rampResetOffsetFlags, 0x40);
              localNeedsDelta |= salCheckVolErrorAndResetDelta(&pb->mix.vAuxBR, &pb->mix.vDeltaAuxBR,
                                                               &dsp_vptr->lastVolRb, dsp_vptr->volRb,
                                                               rampResetOffsetFlags, 0x80);
              if ((localNeedsDelta | (pb->mix.vAuxBL | pb->mix.vAuxBR)) == 0) {
                if ((pb->mix.vAuxAS | pb->mix.vDeltaAuxAS) == 0) {
                  pb->mixerCtrl &= ~0x10;
                }
              } else {
                needsDelta = 1;
              }
            } else {
              pb->mix.vDeltaAuxBL = 0;
              pb->mix.vDeltaAuxBR = 0;
            }
            if (needsDelta != 0) {
              pb->mixerCtrl |= 8;
            } else {
              pb->mixerCtrl &= ~8;
            }
            if (stp->type == SND_STUDIO_TYPE_STD) {
              if ((pb->mix.vS != 0) || (pb->mix.vDeltaS != 0) || (pb->mix.vAuxAS != 0) ||
                  (pb->mix.vDeltaAuxAS != 0) || (pb->mix.vAuxBS != 0) || (pb->mix.vDeltaAuxBS != 0)) {
                pb->mixerCtrl |= 4;
              } else {
                pb->mixerCtrl &= ~4;
              }
            }
            if ((dsp_vptr->changed[0] & 0x200) != 0) {
              pb->itd.targetShiftL = dsp_vptr->itdShiftL;
              pb->itd.targetShiftR = dsp_vptr->itdShiftR;
            }
            if ((dsp_vptr->changed[0] & 0x100) != 0) {
              pb->srcSelect = dsp_vptr->srcTypeSelect;
            }
            if ((dsp_vptr->changed[0] & 0x80) != 0) {
              pb->coefSelect = dsp_vptr->srcCoefSelect;
            }
            mix_start = 0;
            newVoice = 0;
            dsp_vptr->currentAddr = (pb->addr.currentAddressHi << 0x10) | pb->addr.currentAddressLo;
          }
          if ((dsp_vptr->changed[mix_start] & 0x40) != 0) {
            adsrRelease(&dsp_vptr->adsr);
          }
          if ((dsp_vptr->changed[mix_start] & 8) != 0) {
            pb->src.ratioHi = dsp_vptr->pitch[mix_start] >> 0x10;
            pb->src.ratioLo = dsp_vptr->pitch[mix_start];
            dsp_vptr->playInfo.pitch = dsp_vptr->pitch[mix_start];
          }
          VoiceDone = adsrHandle(&dsp_vptr->adsr, &pb->ve.currentVolume, &pb->ve.currentDelta);
          old_adsr_delta = pb->ve.currentDelta;
          for (s = 0; s < 5; s++) {
            pb->update.updNum[s] = 0;
          }
          pptr = (u16 *)dsp_vptr->patchData;
          pend = pptr + 0x40;
          if (mix_start != 0) {
            ;
            pptr[0] = 7;
            pptr[1] = 1;
            pptr += 2;
            pb->update.updNum[mix_start]++;
          }
          sal_update_hostplayinfo(dsp_vptr);
          for (s = mix_start + 1; s < 5; s++) {
            if (VoiceDone != 0) {
              ;
              pptr[0] = 7;
              pptr[1] = 0;
              pptr += 2;
              pb->update.updNum[s]++;
              salSynthSendMessage(dsp_vptr, 0);
              salDeactivateVoice(dsp_vptr);
              break;
            } else {
              if (rampResetOffsetFlags[s] != 0) {
                for (i = 0; i < 9; i++) {
                  if (((1 << i) & rampResetOffsetFlags[s]) != 0) {
                    ;
                    pptr[0] = pbOffsets[i];
                    pptr[1] = 0;
                    pptr += 2;
                    pb->update.updNum[s]++;
                  }
                }
              }
              if ((dsp_vptr->changed[s] & 0x20) != 0) {
                adsrStartRelease(&dsp_vptr->adsr, 10);
                dsp_vptr->postBreak = 1;
              } else if (dsp_vptr->postBreak == 0) {
                if ((dsp_vptr->changed[s] & 0x40) != 0) {
                  adsrRelease(&dsp_vptr->adsr);
                }
                if ((dsp_vptr->changed[s] & 8) != 0) {
                  ;
                  pptr[0] = 0x53;
                  pptr[1] = dsp_vptr->pitch[s] >> 16;
                  pptr[2] = 0x54;
                  pptr[3] = dsp_vptr->pitch[s];
                  pptr += 4;
                  pb->update.updNum[s] += 2;
                  dsp_vptr->playInfo.pitch = dsp_vptr->pitch[s];
                }
              }
              current_delta = dsp_vptr->adsr.currentDelta;
              VoiceDone = adsrHandle(&dsp_vptr->adsr, &adsr_start, &adsr_delta);
              if (old_adsr_delta == adsr_delta) {
                if (current_delta != 0) {
                  ;
                  pptr[0] = 0x32;
                  pptr[1] = adsr_start;
                  pptr += 2;
                  pb->update.updNum[s]++;
                }
              } else {
                ;
                pptr[0] = 0x32;
                pptr[1] = adsr_start;
                pptr[2] = 0x33;
                pptr[3] = adsr_delta;
                pptr += 4;
                pb->update.updNum[s] += 2;
                old_adsr_delta = adsr_delta;
              }
              sal_update_hostplayinfo(dsp_vptr);
            }
          }
          if (VoiceDone != 0) {
            salSynthSendMessage(dsp_vptr, 0);
            salDeactivateVoice(dsp_vptr);
          }
          DCStoreRangeNoSync(dsp_vptr->patchData, (uaddr)pptr - (uaddr)dsp_vptr->patchData);
          cyclesUsed += dspMixerCycles[pb->mixerCtrl] + 0x4FE;
          switch (pb->src.ratioHi) {
          case 0:
          case 1:
            cyclesUsed += dspSRCCycles[pb->src.ratioHi][pb->srcSelect];
            break;
          default:
            cyclesUsed += dspSRCCycles[2][pb->srcSelect];
            break;
          }
          for (s = 0; s < 5; s++) {
            cyclesUsed += pb->update.updNum[s] * 4;
          }
          if (cyclesUsed > (__OSBusClock / 400)) {
            if ((newVoice == 0) && (VoiceDone == 0)) {
              HandleDepopVoice(stp, dsp_vptr);
            }
            salDeactivateVoice(dsp_vptr);
            salSynthSendMessage(dsp_vptr, 1);
            for (v = v - 1; v > 0; v--) {
              if (voices[v - 1]->state == 2) {
                HandleDepopVoice(stp, voices[v - 1]);
              }
              salDeactivateVoice(voices[v - 1]);
              salSynthSendMessage(voices[v - 1], 1);
            }
            for (st1 = st + 1; st1 < salMaxStudioNum; st1++) {
              if (dspStudio[st1].state == 1) {
                for (dsp_vptr = dspStudio[st1].voiceRoot; dsp_vptr; dsp_vptr = next_dsp_vptr) {
                  next_dsp_vptr = dsp_vptr->next;
                  if (dsp_vptr->state == 2) {
                    HandleDepopVoice(&dspStudio[st1], dsp_vptr);
                  }
                  salDeactivateVoice(dsp_vptr);
                  salSynthSendMessage(dsp_vptr, 1);
                }
              }
            }
            break;
          } else {
            if (!last_pb) {
              if ((dspCmdPtr + 3) > (dspCmdMaxPtr - 4)) {
                dspCmdPtr[0] = 13;
                dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
                dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
                size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
                if (dspCmdLastLoad) {
                  dspCmdLastLoad[3] = size;
                  DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
                } else {
                  dspCmdFirstSize = size;
                }
                dspCmdLastLoad = dspCmdPtr;
                dspCmdLastSize = size;
                dspCmdLastBase = dspCmdCurBase;
                dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
                dspCmdMaxPtr = dspCmdPtr + 0xC0;
              }
              dspCmdPtr[0] = 2;
              dspCmdPtr[1] = (u16)((uaddr)pb >> 0x10);
              dspCmdPtr[2] = (u16)(uaddr)pb;
              dspCmdPtr += 3;
              procVoiceFlag = 1;
            } else {
              last_pb->nextHi = (u16)((uaddr)pb >> 16);
              last_pb->nextLo = (u16)(uaddr)pb;
              procVoiceFlag = 1;
              DCFlushRangeNoSync(last_pb, sizeof(_PB));
            }
            last_pb = pb;
          }
        }
      }
      if (procVoiceFlag != 0) {
        if ((dspCmdPtr + 1) > (dspCmdMaxPtr - 4)) {
          dspCmdPtr[0] = 13;
          dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
          dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
          size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
          if (dspCmdLastLoad) {
            dspCmdLastLoad[3] = size;
            DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
          } else {
            dspCmdFirstSize = size;
          }
          dspCmdLastLoad = dspCmdPtr;
          dspCmdLastSize = size;
          dspCmdLastBase = dspCmdCurBase;
          dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
          dspCmdMaxPtr = dspCmdPtr + 0xC0;
        }
        *dspCmdPtr++ = 3;
      }
      if (last_pb) {
        last_pb->nextHi = 0;
        last_pb->nextLo = 0;
        DCFlushRangeNoSync(last_pb, sizeof(_PB));
      }
      getAuxFrame = (salAuxFrame + 1) % 3;
      if (stp->auxAHandler) {
        if ((dspCmdPtr + 5) > (dspCmdMaxPtr - 4)) {
          dspCmdPtr[0] = 13;
          dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
          dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
          size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
          if (dspCmdLastLoad) {
            dspCmdLastLoad[3] = size;
            DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
          } else {
            dspCmdFirstSize = size;
          }
          dspCmdLastLoad = dspCmdPtr;
          dspCmdLastSize = size;
          dspCmdLastBase = dspCmdCurBase;
          dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
          dspCmdMaxPtr = dspCmdPtr + 0xC0;
        }
        dspCmdPtr[0] = 4;
        dspCmdPtr[1] = (u16)((uaddr)stp->auxA[salAuxFrame] >> 16);
        dspCmdPtr[2] = (u16)(uaddr)stp->auxA[salAuxFrame];
        dspCmdPtr[3] = (u16)((uaddr)stp->auxA[getAuxFrame] >> 16);
        dspCmdPtr[4] = (u16)(uaddr)stp->auxA[getAuxFrame];
        dspCmdPtr += 5;
      }
      if (stp->type == SND_STUDIO_TYPE_STD) {
        if (stp->auxBHandler) {
          if ((dspCmdPtr + 5) > (dspCmdMaxPtr - 4)) {
            dspCmdPtr[0] = 13;
            dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
            dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
            size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
            if (dspCmdLastLoad) {
              dspCmdLastLoad[3] = size;
              DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
            } else {
              dspCmdFirstSize = size;
            }
            dspCmdLastLoad = dspCmdPtr;
            dspCmdLastSize = size;
            dspCmdLastBase = dspCmdCurBase;
            dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
            dspCmdMaxPtr = dspCmdPtr + 0xC0;
          }
          dspCmdPtr[0] = 5;
          dspCmdPtr[1] = (u16)((uaddr)stp->auxB[salAuxFrame] >> 16);
          dspCmdPtr[2] = (u16)(uaddr)stp->auxB[salAuxFrame];
          dspCmdPtr[3] = (u16)((uaddr)stp->auxB[getAuxFrame] >> 16);
          dspCmdPtr[4] = (u16)(uaddr)stp->auxB[getAuxFrame];
          dspCmdPtr += 5;
        }
      } else {
        if ((dspCmdPtr + 5) > (dspCmdMaxPtr - 4)) {
          dspCmdPtr[0] = 13;
          dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
          dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
          size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
          if (dspCmdLastLoad) {
            dspCmdLastLoad[3] = size;
            DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
          } else {
            dspCmdFirstSize = size;
          }
          dspCmdLastLoad = dspCmdPtr;
          dspCmdLastSize = size;
          dspCmdLastBase = dspCmdCurBase;
          dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
          dspCmdMaxPtr = dspCmdPtr + 0xC0;
        }
        dspCmdPtr[0] = 16;
        dspCmdPtr[1] = (u16)((uaddr)stp->auxB[salFrame] >> 16);
        dspCmdPtr[2] = (u16)(uaddr)stp->auxB[salFrame];
        dspCmdPtr[3] = (u16)((uaddr)stp->auxB[salFrame ^ 1] >> 16);
        dspCmdPtr[4] = (u16)(uaddr)stp->auxB[salFrame ^ 1];
        dspCmdPtr += 5;
      }
      if ((dspCmdPtr + 3) > (dspCmdMaxPtr - 4)) {
        dspCmdPtr[0] = 13;
        dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
        dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
        size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
        if (dspCmdLastLoad) {
          dspCmdLastLoad[3] = size;
          DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
        } else {
          dspCmdFirstSize = size;
        }
        dspCmdLastLoad = dspCmdPtr;
        dspCmdLastSize = size;
        dspCmdLastBase = dspCmdCurBase;
        dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
        dspCmdMaxPtr = dspCmdPtr + 0xC0;
      }
      dspCmdPtr[0] = 6;
      dspCmdPtr[1] = (u16)((uaddr)stp->main[salFrame] >> 16);
      dspCmdPtr[2] = (u16)(uaddr)stp->main[salFrame];
      dspCmdPtr += 3;
      spb = stp->spb;
      DoDepopFade((s32 *)&spb->dpopLHi, (s16 *)&spb->dpopLDelta, &stp->hostDPopSum.l);
      DoDepopFade((s32 *)&spb->dpopRHi, (s16 *)&spb->dpopRDelta, &stp->hostDPopSum.r);
      DoDepopFade((s32 *)&spb->dpopSHi, (s16 *)&spb->dpopSDelta, &stp->hostDPopSum.s);
      DoDepopFade((s32 *)&spb->dpopALHi, (s16 *)&spb->dpopALDelta, &stp->hostDPopSum.lA);
      DoDepopFade((s32 *)&spb->dpopARHi, (s16 *)&spb->dpopARDelta, &stp->hostDPopSum.rA);
      DoDepopFade((s32 *)&spb->dpopASHi, (s16 *)&spb->dpopASDelta, &stp->hostDPopSum.sA);
      DoDepopFade((s32 *)&spb->dpopBLHi, (s16 *)&spb->dpopBLDelta, &stp->hostDPopSum.lB);
      DoDepopFade((s32 *)&spb->dpopBRHi, (s16 *)&spb->dpopBRDelta, &stp->hostDPopSum.rB);
      DoDepopFade((s32 *)&spb->dpopBSHi, (s16 *)&spb->dpopBSDelta, &stp->hostDPopSum.sB);
      DCFlushRangeNoSync(spb, sizeof(_SPB));
    }
  }
  if ((dspCmdPtr + 3) > (dspCmdMaxPtr - 4)) {
    dspCmdPtr[0] = 13;
    dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
    dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
    size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
    if (dspCmdLastLoad) {
      dspCmdLastLoad[3] = size;
      DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
    } else {
      dspCmdFirstSize = size;
    }
    dspCmdLastLoad = dspCmdPtr;
    dspCmdLastSize = size;
    dspCmdLastBase = dspCmdCurBase;
    dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
    dspCmdMaxPtr = dspCmdPtr + 0xC0;
  }
  dspCmdPtr[0] = 17;
  dspCmdPtr[1] = (u16)((uaddr)dspSurround >> 16);
  dspCmdPtr[2] = (u16)(uaddr)dspSurround;
  dspCmdPtr += 3;
  for (st = 0; st < salMaxStudioNum; st++) {
    if ((dspStudio[st].state == 1) && (dspStudio[st].isMaster != 0)) {
      if ((dspCmdPtr + 3) > (dspCmdMaxPtr - 4)) {
        dspCmdPtr[0] = 13;
        dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
        dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
        size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
        if (dspCmdLastLoad) {
          dspCmdLastLoad[3] = size;
          DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
        } else {
          dspCmdFirstSize = size;
        }
        dspCmdLastLoad = dspCmdPtr;
        dspCmdLastSize = size;
        dspCmdLastBase = dspCmdCurBase;
        dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
        dspCmdMaxPtr = dspCmdPtr + 0xC0;
      }
      dspCmdPtr[0] = 9;
      dspCmdPtr[1] = (u16)((uaddr)dspStudio[st].main[salFrame] >> 16);
      dspCmdPtr[2] = (u16)(uaddr)dspStudio[st].main[salFrame];
      dspCmdPtr += 3;
    }
  }
  if ((dspCmdPtr + 5) > (dspCmdMaxPtr - 4)) {
    dspCmdPtr[0] = 13;
    dspCmdPtr[1] = (u16)((uaddr)dspCmdMaxPtr >> 16);
    dspCmdPtr[2] = (u16)(uaddr)dspCmdMaxPtr;
    size = (((uaddr)(dspCmdPtr + 4) - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
    if (dspCmdLastLoad) {
      dspCmdLastLoad[3] = size;
      DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
    } else {
      dspCmdFirstSize = size;
    }
    dspCmdLastLoad = dspCmdPtr;
    dspCmdLastSize = size;
    dspCmdLastBase = dspCmdCurBase;
    dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;
    dspCmdMaxPtr = dspCmdPtr + 0xC0;
  }
  {
    dspCmdPtr[0] = 14;
    dspCmdPtr[1] = (u16)((uaddr)dspSurround >> 16);
    dspCmdPtr[2] = (u16)(uaddr)dspSurround;
    dspCmdPtr[3] = (u16)((uaddr)dest >> 16);
    dspCmdPtr[4] = (u16)(uaddr)dest;
    dspCmdPtr += 5;
    *dspCmdPtr++ = 15;
    size = (((uaddr)dspCmdPtr - (uaddr)dspCmdCurBase) + 3) & 0xFFFC;
    if (dspCmdLastLoad) {
      dspCmdLastLoad[3] = size;
      DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
    } else {
      dspCmdFirstSize = size;
    }
  }
  DCStoreRangeNoSync(dspCmdCurBase, (uaddr)dspCmdPtr - (uaddr)dspCmdCurBase);
}

#pragma pop


u32 salSynthSendMessage(DSPvoice *dsp_vptr, u32 mesg) {
    return salMessageCallback == NULL ? 0 : salMessageCallback(mesg, dsp_vptr->mesgCallBackUserValue);
}

#pragma push
#pragma opt_common_subs on
void salActivateVoice(DSPvoice *dsp_vptr, u8 studio) {
    if (dsp_vptr->state != 0) {
        salDeactivateVoice(dsp_vptr);
        dsp_vptr->changed[0] |= 0x20;
    }
    dsp_vptr->postBreak = 0;
    if ((dsp_vptr->next = dspStudio[studio].voiceRoot) != NULL) {
        dsp_vptr->next->prev = dsp_vptr;
    }
    dsp_vptr->prev = NULL;
    dspStudio[studio].voiceRoot = dsp_vptr;
    dsp_vptr->startupBreak = 0;
    dsp_vptr->state = 1;
    dsp_vptr->studio = studio;
}
#pragma pop

void salDeactivateVoice(DSPvoice *dsp_vptr) {
    if (dsp_vptr->state != 0) {
        if (dsp_vptr->prev != NULL) {
            dsp_vptr->prev->next = dsp_vptr->next;
        } else {
            dspStudio[dsp_vptr->studio].voiceRoot = dsp_vptr->next;
        }
        if (dsp_vptr->next != NULL) {
            dsp_vptr->next->prev = dsp_vptr->prev;
        }
        dsp_vptr->state = 0;
    }
}

#pragma push
#pragma opt_common_subs on
s32 salAddStudioInput(DSPstudioinfo *stp, SND_STUDIO_INPUT *desc) {
    if (stp->numInputs < 7) {
        stp->in[stp->numInputs].studio = desc->srcStudio;
        stp->in[stp->numInputs].vol = ((u16)desc->vol << 8) | ((u16)desc->vol << 1);
        stp->in[stp->numInputs].volA = ((u16)desc->volA << 8) | ((u16)desc->volA << 1);
        stp->in[stp->numInputs].volB = ((u16)desc->volB << 8) | ((u16)desc->volB << 1);
        stp->in[stp->numInputs].desc = desc;
        ++stp->numInputs;
        return 1;
    }
    return 0;
}
#pragma pop

s32 salRemoveStudioInput(DSPstudioinfo *stp, SND_STUDIO_INPUT *desc) {
    s32 i;

    for (i = 0; i < stp->numInputs; i++) {
        if (stp->in[i].desc == desc) {
            for (; i <= stp->numInputs - 2; i++) {
                stp->in[i] = stp->in[i + 1];
            }
            stp->numInputs--;
            return 1;
        }
    }
    return 0;
}

void salHandleAuxProcessing(void) {
    u8 st;
    s32 *work;
    DSPstudioinfo *sp;
    SND_AUX_INFO ai;

    st = 0;
    sp = dspStudio;
    while (st < salMaxStudioNum) {
        if (sp->state == 1) {
            if (sp->auxAHandler != NULL) {
                work = sp->auxA[(salAuxFrame + 2) % 3];
                ai.data.bufferUpdate.left = work;
                ai.data.bufferUpdate.right = work + 0xa0;
                ai.data.bufferUpdate.surround = work + 0x140;
                sp->auxAHandler(0, &ai, sp->auxAUser);
                DCFlushRangeNoSync(work, DSP_STUDIO_BUFFER_SIZE);
            }
            if (sp->type == SND_STUDIO_TYPE_STD && sp->auxBHandler != NULL) {
                work = sp->auxB[(salAuxFrame + 2) % 3];
                ai.data.bufferUpdate.left = work;
                ai.data.bufferUpdate.right = work + 0xa0;
                ai.data.bufferUpdate.surround = work + 0x140;
                sp->auxBHandler(0, &ai, sp->auxBUser);
                DCFlushRangeNoSync(work, DSP_STUDIO_BUFFER_SIZE);
            }
        }
        st++;
        sp++;
    }
}

}
