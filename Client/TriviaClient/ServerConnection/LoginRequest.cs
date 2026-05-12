using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class LoginRequest
    {
        [JsonProperty("username")]// to match the expected JSON property name in the server
        public string Username { get; set; } = "";

        [JsonProperty("password")]
        public string Password { get; set; } = "";
    }
}
