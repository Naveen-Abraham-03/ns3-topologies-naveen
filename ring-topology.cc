#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/internet-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main() {

    NodeContainer nodes;
    nodes.Create(16);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    InternetStackHelper stack;
    stack.Install(nodes);

    Ipv4AddressHelper address;

    for (uint32_t i = 0; i < 16; i++) {

        NodeContainer pair(nodes.Get(i), nodes.Get((i + 1) % 16));
        NetDeviceContainer dev = p2p.Install(pair);

        std::ostringstream subnet;
        subnet << "10.3." << i + 1 << ".0";

        address.SetBase(subnet.str().c_str(), "255.255.255.0");
        address.Assign(dev);
    }

    AnimationInterface anim("ring.xml");

    Simulator::Stop(Seconds(5));
    Simulator::Run();
    Simulator::Destroy();

    return 0;
}
