#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/csma-module.h"
#include "ns3/internet-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main() {

    NodeContainer nodes;
    nodes.Create(15);

    CsmaHelper csma;
    csma.SetChannelAttribute("DataRate", StringValue("100Mbps"));
    csma.SetChannelAttribute("Delay", TimeValue(NanoSeconds(6560)));

    NetDeviceContainer devices = csma.Install(nodes);

    InternetStackHelper stack;
    stack.Install(nodes);

    Ipv4AddressHelper address;
    address.SetBase("10.2.0.0", "255.255.255.0");
    address.Assign(devices);

    AnimationInterface anim("bus.xml");

    Simulator::Stop(Seconds(5));
    Simulator::Run();
    Simulator::Destroy();

    return 0;
}
