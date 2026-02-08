#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
    NodeContainer nodes;
    nodes.Create(5);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    InternetStackHelper stack;
    stack.Install(nodes);

    Ipv4AddressHelper address;
    int subnet = 1;

    for (uint32_t i = 0; i < nodes.GetN(); i++)
    {
        for (uint32_t j = i + 1; j < nodes.GetN(); j++)
        {
            NodeContainer pair(nodes.Get(i), nodes.Get(j));
            NetDeviceContainer dev = p2p.Install(pair);

            std::ostringstream subnetAddr;
            subnetAddr << "10.1." << subnet++ << ".0";

            address.SetBase(subnetAddr.str().c_str(), "255.255.255.0");
            address.Assign(dev);
        }
    }

    AnimationInterface anim("mesh.xml");

    Simulator::Run();
    Simulator::Destroy();
}

