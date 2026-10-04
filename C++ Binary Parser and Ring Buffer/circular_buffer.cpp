#include <iostream> 
#include <cstdint>


class CircularQueue{
    private:
        static const int SIZE = 256;
        int front; // front of queue oldest inputted value
        int rear; // back of queue always empty just signals where next enqueued byte goes
        uint8_t queue[SIZE];

        

    public:
        CircularQueue(){
        front = 0;
        rear = 0;
        }
        bool queueFull(){
                return (rear + 1) % SIZE == front;
            } 
        bool queueEmpty(){
                return front == rear;
            }

        int numberCount(){
                return (rear-front + SIZE) % SIZE;
            }

        bool enqueue(uint8_t in_item){ // in_item is byte you want to add to enqueue
            if ((rear + 1) % SIZE == front){
                return false;
            }
            queue[rear] = in_item;
            rear = (rear + 1) % SIZE;
            return true;
            
        }

        bool dequeue(uint8_t& out_item){ // byte being removed by dequeue
            if (queueEmpty()){
                return false;
            }
            out_item = queue[front]; 
            front = (front + 1) %  SIZE;
            return true;
        }
    };
        uint8_t packetHeader(uint8_t channelID, uint8_t error_flag){
            //packetHeader (15,1); goes into main()
            uint8_t shifted_channel = (channelID << 4);
            uint8_t shifted_flag = (error_flag << 3);
            uint8_t combined_header = (shifted_channel | shifted_flag ); // header just catches the merged combined byte. just stores it in new varible
            return combined_header;
        }

         void packetDecoder(uint8_t combined_header, uint8_t& ID_output, uint8_t& flag_output ){ 
            ID_output = combined_header >> 4;
            flag_output = (combined_header >> 3) & 0x01;
        }

        #pragma pack (push, 1)

        struct packet{
            uint8_t combined_header; //combined of channelID and error_flag
            uint8_t fake_value1; // first simualted fake sensor value
            uint8_t fake_value2; // simulated fake sensor value 
            uint8_t stored_checksum; // holds actual checksum value stored_checksum same as corrupt_checksum
        };

        #pragma pack (pop)

        uint8_t checksum(uint8_t combined_header, uint8_t fake_value1, uint8_t fake_value2){ // checksum is naame for funcion that calcujlates the 3 data bytes
            uint8_t byte_sum = combined_header ^ fake_value1 ^ fake_value2; // // byte_sum is computing all 3 values and their bytes and combines into a single byte
            return byte_sum;

        }

        bool verify_checksum(uint8_t combined_header, uint8_t fake_value1, uint8_t fake_value2, uint8_t corrupt_checksum){ // verify_checksum function that checks if checksum matches
            uint8_t correct_checksum = checksum(combined_header, fake_value1, fake_value2); // correct_checksum holds what the value of the data should be
            return correct_checksum ==  corrupt_checksum; //stored_checksum is value that came with packet
            
        };


    int main(){
        CircularQueue CQ; // basically standds for create a new circularqueue object and call it. CQ is the object 
        CQ.enqueue(10);
        CQ.enqueue(30);
        CQ.enqueue(140);
        CQ.enqueue(50);
        std::cout << "Hi im matt" <<  CQ.numberCount() << std::endl;

        uint8_t combined_header = packetHeader(10,1);
        std::cout << (int) combined_header << std::endl;

        uint8_t decoded_channel;
        uint8_t decoded_flag;

        packetDecoder(combined_header, decoded_channel, decoded_flag);
        std:: cout<< "decoded_channel: "<< (int) decoded_channel << std::endl;
        std:: cout<< "decoded_flag: "<< (int) decoded_flag << std::endl;

        packet myPacket;
        myPacket.combined_header = packetHeader(10,1); // channel 10, error flag on
        myPacket.fake_value1 = 100;
        myPacket.fake_value2 = 255;
        myPacket.stored_checksum = checksum(myPacket.combined_header, myPacket.fake_value1, myPacket.fake_value2);
        
        //validation
        bool Valid = verify_checksum(myPacket.combined_header, myPacket.fake_value1, myPacket.fake_value2, myPacket.stored_checksum);
        std::cout << "Packet valid? " << Valid << std::endl;
        
        // purposely corrupt again
        myPacket.fake_value1 = 999 % 256;  // change the data AFTER the checksum was already calculated — simulating corruption
        bool isValidAfterCorruption = verify_checksum(myPacket.combined_header, myPacket.fake_value1, myPacket.fake_value2, myPacket.stored_checksum);
        std::cout << "Packet valid after corruption? " << isValidAfterCorruption << std::endl;


        uint8_t rawBytes[4] = { packetHeader(5, 0), 88, 44, 0 };
        rawBytes[3] = checksum(rawBytes[0], rawBytes[1], rawBytes[2]);  // fill in a real checksum

        packet* packetPtr = reinterpret_cast<packet*>(rawBytes);

        std::cout << "Raw-cast header: " << (int)packetPtr->combined_header << std::endl;
        std::cout << "Raw-cast value1: " << (int)packetPtr->fake_value1 << std::endl;
        std::cout << "Raw-cast value2: " << (int)packetPtr->fake_value2 << std::endl;

        bool rawValid = verify_checksum(packetPtr->combined_header, packetPtr->fake_value1, packetPtr->fake_value2, packetPtr->stored_checksum);
        std::cout << "Raw-cast packet valid? " << rawValid << std::endl;
        return 0;
    }