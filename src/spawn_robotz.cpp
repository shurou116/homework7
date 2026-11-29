#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "turtlesim/srv/spawn.hpp"

class SpawnRobotz : public rclcpp::Node
{
public:
  SpawnRobotz()
  : Node("spawn_robotz")
  {
    name_ = declare_parameter<std::string>("name", "robotz");
    x_ = declare_parameter<double>("x", 2.0);
    y_ = declare_parameter<double>("y", 2.0);
    theta_ = declare_parameter<double>("theta", 0.0);
    client_ = create_client<turtlesim::srv::Spawn>("/spawn");
  }

  bool spawn()
  {
    RCLCPP_INFO(get_logger(), "Waiting for the /spawn service ...");
    int attempts = 0;
    while (rclcpp::ok() && !client_->service_is_ready()) {
      if (attempts % 5 == 0) {
        RCLCPP_WARN(
          get_logger(),
          "/spawn is not available yet; make sure turtlesim_node is running");
      }
      ++attempts;
      rclcpp::sleep_for(std::chrono::seconds(1));
    }

    if (!rclcpp::ok()) {
      RCLCPP_ERROR(
        get_logger(), "Interrupted before the /spawn service became available");
      return false;
    }

    auto request = std::make_shared<turtlesim::srv::Spawn::Request>();
    request->x = x_;
    request->y = y_;
    request->theta = theta_;
    request->name = name_;

    RCLCPP_INFO(
      get_logger(), "Requesting turtle '%s' at x=%.1f, y=%.1f, theta=%.1f",
      name_.c_str(), x_, y_, theta_);
    auto future = client_->async_send_request(request);

    if (rclcpp::spin_until_future_complete(shared_from_this(), future) !=
      rclcpp::FutureReturnCode::SUCCESS)
    {
      RCLCPP_ERROR(
        get_logger(),
        "Failed to call /spawn: the service call did not complete. "
        "Check that turtlesim_node is still running");
      return false;
    }

    const auto response = future.get();
    if (response->name != name_) {
      RCLCPP_ERROR(
        get_logger(), "Spawn returned an unexpected name '%s' instead of '%s'",
        response->name.c_str(), name_.c_str());
      return false;
    }

    RCLCPP_INFO(
      get_logger(), "Spawned turtle '%s' successfully", response->name.c_str());
    return true;
  }

private:
  std::string name_;
  double x_{2.0};
  double y_{2.0};
  double theta_{0.0};
  rclcpp::Client<turtlesim::srv::Spawn>::SharedPtr client_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<SpawnRobotz>();
  const bool success = node->spawn();
  node.reset();
  rclcpp::shutdown();
  return success ? 0 : 1;
}
