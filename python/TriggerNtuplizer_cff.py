import FWCore.ParameterSet.Config as cms


patTriggerUnpacker = cms.EDProducer(
    "PATTriggerObjectStandAloneUnpacker",
    patTriggerObjectsStandAlone=cms.InputTag("slimmedPatTrigger"),
    triggerResults=cms.InputTag(""),
    unpackFilterLabels=cms.bool(False),
)


triggerNtuplizer = cms.EDAnalyzer(
    "TriggerNtuplizer",
    hltPathList=cms.untracked.vstring(["HLT_Ele30_WPTight_Gsf_v*"]),
    triggerResults=cms.InputTag(""),
    triggerObjects=cms.InputTag("patTriggerUnpacker"),
)


triggerNtuplizerSequence = cms.Sequence(patTriggerUnpacker + triggerNtuplizer)
