// GOG RVAs 0xa4c40 and 0xa4c50: repair/rearm wrappers; names provisional.

extern "C" void __fastcall InstallationServiceDispatch(void *object,
                                                       int phase);

extern "C" void __fastcall Unitact_RepairServiceWrapper(void *object)
{
    InstallationServiceDispatch(object, 13);
}

extern "C" void __fastcall Unitact_RearmService(void *unit) {
    InstallationServiceDispatch(unit, 14);
}
