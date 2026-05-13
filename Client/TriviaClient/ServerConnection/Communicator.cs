using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Net.Sockets;

namespace TriviaClient.ServerConnection
{
    internal class Communicator
    {
        private JsonRequestSerializer _jsonRequestSerializer;
        private JsonResponseDeserializer _jsonResponseDeserializer;
        private TcpClient _tcpClient;
        private NetworkStream _serverStream;
        public Communicator(string ip, int port)
        {
            _tcpClient = new TcpClient(ip, port);
            _serverStream = _tcpClient.GetStream();

            _jsonRequestSerializer = new JsonRequestSerializer();
            _jsonResponseDeserializer = new JsonResponseDeserializer();
        }

        //public Tres SendRequest<Treq,Tres>(byte code, Treq request)
        //{
        //    byte[] serializedRequest = _jsonRequestSerializer.SerializeRequest<Treq>(code, request);

        //    return default(Tres);
        //}



    }
}
