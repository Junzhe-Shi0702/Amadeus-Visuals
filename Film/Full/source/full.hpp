#pragma once
#include "audio.hpp"
#include "cels.hpp"
#include "livecall.hpp"
#include "neighborhood.hpp"
#include "clockwork.hpp"
#include "weatherplay.hpp"
#include "glass.hpp"
#include "labstreet.hpp"
#include "puzzle.hpp"
#include "cortex.hpp"
#include "maho.hpp"
#include "departure.hpp"
#include "rail.hpp"
#include "years.hpp"
#include "recorder.hpp"
#include "duet.hpp"
#include "altair.hpp"
#include "voices.hpp"
#include "emergency.hpp"
#include "broadcast.hpp"
#include "telegraph.hpp"
#include "skywire.hpp"
#include "illumination.hpp"
#include "travel.hpp"
#include "chronicle.hpp"
#include "lastdrop.hpp"
#include "reader.hpp"
#include "onrecord.hpp"
#include "envelope.hpp"
#include "sunset.hpp"
#include "port.hpp"
#include "proofsheet.hpp"
#include "cafe_05l.hpp"
#include "notes_05n.hpp"
#include "sight_05m.hpp"
#include "vault_05n.hpp"
#include "return_05m.hpp"
#include "passage_05n.hpp"
#include "coda.hpp"
#include "period_lab.hpp"
#include "period_record.hpp"
#include "period_pc.hpp"
#if __has_include("rainwalk_05h.hpp")
#include "rainwalk_05h.hpp"
#define WITH_RAIN05H 1
#endif
#if __has_include("jr_05h.hpp")
#include "jr_05h.hpp"
#define WITH_JR05H 1
#endif
#include "inside_05j.hpp"
#include "akiba_05k.hpp"
namespace longplay {
struct Story:art::Film{
 Audio track;
 void init(){
   art::Film::build();
   letter::build(c);rain::build(c);shelter::build(c);blocklab::build(c);
#ifdef WITH_RAIN05H
   season::build(c);
#endif
   puzzle::build(c);cortex::build(c);maho::build(c);
   depart::build(c);railpass::build(c);yearrun::build(c);recorder::build(c);
   duet::build(c);altair::build(c);voices::build(c);broadcast::build(c);telegram::build(c);silverwire::build(c);neighborhood::build(c);cel::build(c);livecall::build(c);vignette::build(c);chronicle::build(c);reader::build(c);proofsheet::build(c);onrecord::build(c);envelope::build(c);port::build(c);sunset::build(c);buildShelf();buildLeap();buildLanding();buildReturnVoice();buildBeta();closing::build(c);period_lab::build(c);period_record::build(c);pc88::build(c);
#ifdef WITH_JR05H
   jr05h::build(c);
   express05j::build(c);darkroom05j::build(c);crossing05k::build(c);cafe05l::build(c);return05m::build(c);vault05n::build(c);notes05n::build(c);
#endif
 }
 #include "opening.inc"
 #include "pathways.inc"
 #include "finale.inc"
 #include "lineage.inc"
 #include "splinter.inc"
 #include "passages.inc"
 #include "circuit.inc"
 #include "recall.inc"
 #include "lightcone.inc"
 #include "hall.inc"
 #include "unmount.inc"
 #include "folio.inc"
 #include "returnvoice.inc"
 #include "landing.inc"
 #include "farewell.inc"
 #include "betatape.inc"
 #include "edit_05h.inc"
 #include "direct.inc"
};
}
