using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Threading.Tasks;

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

        ~Communicator()
        {
            _tcpClient.Close();
            _serverStream.Close();
        }

        public Tres SendRequest<Treq,Tres>(byte code, Treq request)
        {
            byte[] serializedRequest = _jsonRequestSerializer.SerializeRequest<Treq>(code, request);
            _serverStream.Write(serializedRequest, 0, serializedRequest.Length);

            byte[] buffer = new byte[1+4]; // contains code and size
            byte[] lengthBytes = new byte[4];
            int bytesRead = _serverStream.Read(buffer, 0, buffer.Length);

            Array.Copy(buffer, 1, lengthBytes, 0, 4);
            Array.Reverse(lengthBytes);// match the server order
            int length = BitConverter.ToInt32(lengthBytes, 0);

            byte[] jsonBytes = new byte[length];
            bytesRead = _serverStream.Read(jsonBytes, 0, jsonBytes.Length);

            return _jsonResponseDeserializer.DeserializeResponse<Tres>(jsonBytes);
        }



    }
}
