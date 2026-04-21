// system include files
#include <memory>
#include <cmath>
#include <regex>
#include <string>
#include <vector>

// user include files

#include "CommonTools/UtilAlgos/interface/TFileService.h"

#include "DataFormats/Common/interface/TriggerResults.h"
#include "DataFormats/PatCandidates/interface/TriggerObjectStandAlone.h"

#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/Utilities/interface/InputTag.h"

#include "HLTrigger/HLTcore/interface/HLTConfigProvider.h"

#include "SimDataFormats/GeneratorProducts/interface/GenEventInfoProduct.h"
#include "TauAnalysis/TriggerNtuples/interface/HighLevelTriggerPath.h"
#include <TTree.h>

using namespace edm;
using namespace pat;
using namespace std;

class TriggerNtuplizer : public one::EDAnalyzer<one::WatchRuns, one::SharedResources> {
public:
  explicit TriggerNtuplizer(const ParameterSet&);
  ~TriggerNtuplizer() {}
  static void fillDescriptions(ConfigurationDescriptions& descriptions);

private:
  virtual void beginJob() override;
  virtual void endJob() override;
  virtual void beginRun(const Run&, const EventSetup&) override;
  virtual void endRun(const Run&, const EventSetup&) override;
  virtual void analyze(const Event&, const EventSetup&) override;
  const bool isSelectedHLTPath(const string& path);

  HLTConfigProvider hltConfig_;

  EDGetTokenT<TriggerResults> triggerResults_;
  EDGetTokenT<vector<TriggerObjectStandAlone>> triggerObjects_;

  EDGetTokenT<GenEventInfoProduct> genEvtInfo_;
  vector<string> hltPathList_;
  bool isMC_;
  bool isEmb_;
  string triggerResultsProcess_;

  Service<TFileService> fs_;

  vector<shared_ptr<HighLevelTriggerPath>> hltPaths_;

  TTree* eventsTree_;
  long int lumiEv_;
  long int runEv_;
  long int eventEv_;
  vector<float> triggerObjectPt_;
  vector<float> triggerObjectEta_;
  vector<float> triggerObjectPhi_;
  vector<float> triggerObjectMass_;
  vector<int> triggerObjectCharge_;
  vector<int> triggerObjectPdgId_;
  vector<vector<int>> triggerObjectType_;
  vector<int> triggerObjectModuleIndex_;
  vector<int> eventHltPathIndex_;
  vector<int> eventHltPathLastModule_;
  vector<int> eventHltPathLastModuleState_;

  TTree* hltTree_;
  long int runTr_;
  string hltGlobalTag_;
  string hltTableName_;
  string hltPathName_;
  string hltPathVersion_;
  int hltPathIndex_;
  vector<string> hltPathModules_;
  vector<string> hltPathModulesSaveTags_;
};

TriggerNtuplizer::TriggerNtuplizer(const ParameterSet& iConfig)
    : triggerResults_(consumes<TriggerResults>(iConfig.getParameter<InputTag>("triggerResults"))),
      triggerObjects_(consumes<vector<TriggerObjectStandAlone>>(iConfig.getParameter<InputTag>("triggerObjects"))),
      hltPathList_(iConfig.getUntrackedParameter<vector<string>>("hltPathList", hltPathList_)),
      triggerResultsProcess_(iConfig.getParameter<InputTag>("triggerResults").process()) {
  hltPaths_ = vector<shared_ptr<HighLevelTriggerPath>>();

  lumiEv_ = -1;
  runEv_ = -1;
  eventEv_ = -1;
  triggerObjectPt_ = vector<float>();
  triggerObjectEta_ = vector<float>();
  triggerObjectPhi_ = vector<float>();
  triggerObjectMass_ = vector<float>();
  triggerObjectCharge_ = vector<int>();
  triggerObjectPdgId_ = vector<int>();
  triggerObjectType_ = vector<vector<int>>();
  triggerObjectModuleIndex_ = vector<int>();
  eventHltPathIndex_ = vector<int>();
  eventHltPathLastModule_ = vector<int>();
  eventHltPathLastModuleState_ = vector<int>();

  runTr_ = -1;
  hltGlobalTag_ = "";
  hltTableName_ = "";
  hltPathName_ = "";
  hltPathVersion_ = "";
  hltPathIndex_ = -1;
  hltPathModules_ = vector<string>();
  hltPathModulesSaveTags_ = vector<string>();
}

void TriggerNtuplizer::fillDescriptions(ConfigurationDescriptions& descriptions) {
  //The following says we do not know what parameters are allowed so do no validation
  // Please change this to state exactly what you do use, even if it is no parameters
  ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);
}

void TriggerNtuplizer::beginJob() {
  eventsTree_ = fs_->make<TTree>("Events", "Events");
  eventsTree_->Branch("lumi", &lumiEv_, "lumi/L");
  eventsTree_->Branch("run", &runEv_, "run/L");
  eventsTree_->Branch("event", &eventEv_, "event/L");
  eventsTree_->Branch("triggerObjectPt", &triggerObjectPt_);
  eventsTree_->Branch("triggerObjectEta", &triggerObjectEta_);
  eventsTree_->Branch("triggerObjectPhi", &triggerObjectPhi_);
  eventsTree_->Branch("triggerObjectMass", &triggerObjectMass_);
  eventsTree_->Branch("triggerObjectCharge", &triggerObjectCharge_);
  eventsTree_->Branch("triggerObjectPdgId", &triggerObjectPdgId_);
  eventsTree_->Branch("triggerObjectType", &triggerObjectType_);
  eventsTree_->Branch("triggerObjectModuleIndex", &triggerObjectModuleIndex_);
  eventsTree_->Branch("hltPathIndex", &eventHltPathIndex_);
  eventsTree_->Branch("hltPathLastModule", &eventHltPathLastModule_);
  eventsTree_->Branch("hltPathLastModuleState", &eventHltPathLastModuleState_);

  hltTree_ = fs_->make<TTree>("HLT", "HLT");
  hltTree_->Branch("run", &runTr_, "run/L");
  hltTree_->Branch("hltTableName", &hltTableName_);
  hltTree_->Branch("hltGlobalTag", &hltGlobalTag_);
  hltTree_->Branch("hltPathName", &hltPathName_);
  hltTree_->Branch("hltPathVersion", &hltPathVersion_);
  hltTree_->Branch("hltPathIndex", &hltPathIndex_);
  hltTree_->Branch("hltPathModules", &hltPathModules_);
  hltTree_->Branch("hltPathModulesSaveTags", &hltPathModulesSaveTags_);
}

void TriggerNtuplizer::beginRun(const Run& run, const EventSetup& setup) {
  bool changed = true;

  // initialize the config for this run
  hltConfig_.init(run, setup, triggerResultsProcess_, changed);

  if (changed) {
    // empty the old filter list, paths of different runs might have different version numbers
    hltPaths_.clear();

    // get the table name and the global tag
    hltTableName_ = hltConfig_.tableName();
    hltGlobalTag_ = hltConfig_.globalTag();

    runTr_ = run.id().run();

    // loop through all trigger paths and process paths that have been selected in the python config file
    vector<string> triggerNames = hltConfig_.triggerNames();
    for (size_t i = 0; i < triggerNames.size(); ++i) {
      string fullName = triggerNames.at(i);
      if (!isSelectedHLTPath(fullName)) {
        continue;
      }
      shared_ptr<HighLevelTriggerPath> hltPath = make_shared<HighLevelTriggerPath>(
          fullName, i, hltConfig_.moduleLabels(fullName), hltConfig_.saveTagsModules(fullName));
      hltPaths_.push_back(hltPath);

      hltPathModules_.clear();
      hltPathModulesSaveTags_.clear();

      hltPathName_ = hltPath->get_fullName();
      hltPathVersion_ = "v";
      hltPathIndex_ = hltPath->get_index();
      hltPathModulesSaveTags_.clear();
      for (const string& module : hltPath->get_modules()) {
        hltPathModules_.push_back(module);
      }
      for (const string& module : hltPath->get_modulesSaveTags()) {
        hltPathModulesSaveTags_.push_back(module);
      }
      hltTree_->Fill();
    }
  }
}

void TriggerNtuplizer::analyze(const Event& event, const EventSetup& setup) {
  Handle<TriggerResults> triggerResults;
  Handle<vector<TriggerObjectStandAlone>> triggerObjects;

  event.getByToken(triggerResults_, triggerResults);
  event.getByToken(triggerObjects_, triggerObjects);

  lumiEv_ = event.luminosityBlock();
  runEv_ = event.id().run();
  eventEv_ = event.id().event();

  eventHltPathIndex_.clear();
  eventHltPathLastModule_.clear();
  eventHltPathLastModuleState_.clear();

  for (const shared_ptr<HighLevelTriggerPath> &hltPath : hltPaths_) {
    int hltPathIndex = hltConfig_.triggerIndex(hltPath->get_fullName());
    eventHltPathIndex_.push_back(hltPathIndex);
    eventHltPathLastModule_.push_back((*triggerResults).index(hltPathIndex));
    eventHltPathLastModuleState_.push_back((*triggerResults).state(hltPathIndex));
  }

  triggerObjectPt_.clear();
  triggerObjectEta_.clear();
  triggerObjectPhi_.clear();
  triggerObjectMass_.clear();
  triggerObjectCharge_.clear();
  triggerObjectPdgId_.clear();
  triggerObjectType_.clear();
  triggerObjectModuleIndex_.clear();
  cout << "Number of trigger objects: " << triggerObjects->size() << endl;
  for (const TriggerObjectStandAlone& trigObj : *triggerObjects) {
    // cout << "Trig obj pt: " << trigObj.pt() << ", eta: " << trigObj.eta() << ", phi: " << trigObj.phi()
        //  << ", mass: " << trigObj.mass() << ", charge: " << trigObj.charge() << ", pdgId: " << trigObj.pdgId()
        //  << endl;
    triggerObjectPt_.push_back(trigObj.pt());
    triggerObjectEta_.push_back(trigObj.eta());
    triggerObjectPhi_.push_back(trigObj.phi());
    triggerObjectMass_.push_back(trigObj.mass());
    triggerObjectCharge_.push_back(trigObj.charge());
    triggerObjectPdgId_.push_back(trigObj.pdgId());
    triggerObjectType_.push_back(trigObj.triggerObjectTypes());
  }

  eventsTree_->Fill();
}

void TriggerNtuplizer::endJob() {}

const bool TriggerNtuplizer::isSelectedHLTPath(const string& path) {
  for (const string& name : hltPathList_) {
    // the selected HLT path name can differ from the actual name by a version suffix
    // make a regex matching in order to identify whether we have a selected HLT path here
    char buffer[1024];
    snprintf(buffer, 1024, "^%s_v\\d+$", name.c_str());
    string selPathPattern(buffer);
    regex selPathRegex(selPathPattern);
    smatch match;
    if (regex_match(path, match, selPathRegex)) {
      return true;
    }
  }

  // if no match has been found, this HLT path is not in the list of selected HLT paths
  return false;
}

//
// dummy implementations of EDAnalyzer methods that are not used
//

void TriggerNtuplizer::endRun(const Run& run, const EventSetup& setup) {}

//define this as a plug-in
DEFINE_FWK_MODULE(TriggerNtuplizer);
