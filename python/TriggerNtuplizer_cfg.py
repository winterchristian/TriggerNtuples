import argparse

import FWCore.ParameterSet.Config as cms


# define command-line options
parser = argparse.ArgumentParser(
    description="Process tau trigger events for embedding or MC simulation."
)
parser.add_argument(
    "--triggerCollection",
    required=True,
    help="The trigger collection that contains the data of interest.",
)
parser.add_argument(
    "--hltPaths",
    required=True,
    nargs="+",
    help="List of HLT paths to regard when processing these events.",
)
parser.add_argument(
    "--inputFiles",
    required=True,
    nargs="+",
    help="Input ROOT files to process.",
)
parser.add_argument(
    "--outputFile",
    required=True,
    help="Output ROOT file path.",
)

args = parser.parse_args()

# break if the list of input files is too long
if len(args.inputFiles) > 255:
    raise RuntimeError(
        "the 'cms.Source' source object is not capable of taking more than 255 input files"
    )

# define the process
process = cms.Process("TriggerNtuplizer")

# number of events being processed
process.maxEvents = cms.untracked.PSet(input=cms.untracked.int32(-1))

# verbosity
# process.load("FWCore.MessageService.MessageLogger_cfi")
# process.MessageLogger.cerr.FwkReport.reportEvery = 100

# input files
process.source = cms.Source(
    "PoolSource",
    fileNames=cms.untracked.vstring(*args.inputFiles),
    bypassVersionCheck=cms.untracked.bool(True),
)
# the ntuplizer plugin
process.load("TauAnalysis.TriggerNtuples.TriggerNtuplizer_cff")

# initialize the HLT path argument of the ntuplizer correctly
process.triggerNtuplizer.hltPathList = cms.untracked.vstring(args.hltPaths)
# triggerResults = args.triggerCollection.split(":")
# if len(triggerResults) == 2:
#     triggerResults = [triggerResults[0], "", triggerResults[1]]
#
process.triggerNtuplizer.triggerResults = cms.InputTag(args.triggerCollection)
process.patTriggerUnpacker.triggerResults = cms.InputTag(args.triggerCollection)
# service that provides the output file
process.TFileService = cms.Service(
    "TFileService",
    fileName=cms.string(args.outputFile),
)

# process path
process.p = cms.Path(process.triggerNtuplizerSequence)
